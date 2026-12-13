@echo off
setlocal EnableExtensions

rem ============================================================================
rem  Stellaris Fleet Sort v1.0.1 - MSVC x64 Build Script
rem  Supports pre-initialized MSVC environments (e.g. CI / Developer Prompt)
rem  or automatic Visual Studio / Build Tools detection via vswhere.exe.
rem  Optional override: set VCVARS=<path-to-vcvars64.bat>
rem ============================================================================

set "VERSION=v1.0.1"
set "ROOT=%~dp0"

echo === Stellaris Fleet Sort %VERSION% Build ===

set "HAS_CL="
set "HAS_ML64="
where cl.exe >nul 2>&1 && set "HAS_CL=1"
where ml64.exe >nul 2>&1 && set "HAS_ML64=1"

if defined HAS_CL if defined HAS_ML64 (
    echo [ENV] Using MSVC x64 toolchain already in PATH.
    goto :toolchain_ready
)

if not defined VCVARS goto :detect_vswhere
if exist "%VCVARS%" goto :call_vcvars
echo [ERROR] Custom VCVARS not found: "%VCVARS%"
exit /b 1

:detect_vswhere
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" set "VSWHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :vswhere_done

set "VS_INSTALL="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do if not defined VS_INSTALL set "VS_INSTALL=%%I"
if not defined VS_INSTALL for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -property installationPath`) do if not defined VS_INSTALL set "VS_INSTALL=%%I"

if not defined VS_INSTALL goto :vswhere_done
if exist "%VS_INSTALL%\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%VS_INSTALL%\VC\Auxiliary\Build\vcvars64.bat"

:vswhere_done
if defined VCVARS goto :call_vcvars
echo [ERROR] Could not locate Visual Studio / Build Tools with MSVC x64 (vcvars64.bat).
echo         Please install Visual Studio C++ x64 build tools, run from x64 Native Tools Command Prompt,
echo         or set VCVARS to the full path of vcvars64.bat.
exit /b 1

:call_vcvars
echo [ENV] Initializing MSVC x64 environment: "%VCVARS%"
call "%VCVARS%" >nul
if errorlevel 1 (
    echo [ERROR] Failed to initialize MSVC environment from "%VCVARS%".
    exit /b 1
)

:toolchain_ready
where cl.exe >nul 2>&1
if errorlevel 1 (
    echo [ERROR] cl.exe not found in PATH after environment setup.
    exit /b 1
)
where ml64.exe >nul 2>&1
if errorlevel 1 (
    echo [ERROR] ml64.exe not found in PATH after environment setup.
    exit /b 1
)

pushd "%ROOT%"
if not exist "build" mkdir "build"

echo [1/4] Assembling winmm_proxy.asm...
ml64 /nologo /c /Fo"build\winmm_proxy_asm.obj" "src\winmm_proxy.asm"
if errorlevel 1 goto :fail

echo [2/4] Compiling MinHook (C)...
cl /nologo /O2 /MT /W3 /DNDEBUG /c /Fo"build\\" ^
    /I"third_party\minhook\include" ^
    "third_party\minhook\src\buffer.c" ^
    "third_party\minhook\src\hook.c" ^
    "third_party\minhook\src\trampoline.c" ^
    "third_party\minhook\src\hde\hde64.c"
if errorlevel 1 goto :fail

echo [3/4] Compiling Dear ImGui (C++)...
cl /nologo /O2 /MT /EHsc /std:c++17 /utf-8 /W3 /DNDEBUG /c /Fo"build\\" ^
    /I"third_party\imgui" ^
    "third_party\imgui\imgui.cpp" ^
    "third_party\imgui\imgui_draw.cpp" ^
    "third_party\imgui\imgui_tables.cpp" ^
    "third_party\imgui\imgui_widgets.cpp" ^
    "third_party\imgui\imgui_impl_win32.cpp" ^
    "third_party\imgui\imgui_impl_dx11.cpp"
if errorlevel 1 goto :fail

echo [4/4] Compiling plugin sources and linking winmm.dll...
cl /nologo /O2 /MT /EHsc /std:c++17 /utf-8 /W3 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /c /Fo"build\\" ^
    /I"src" ^
    /I"third_party\minhook\include" ^
    /I"third_party\imgui" ^
    "src\winmm_proxy.cpp" ^
    "src\logger.cpp" ^
    "src\game_api.cpp" ^
    "src\sort_state.cpp" ^
    "src\game_hooks.cpp" ^
    "src\overlay_dx11.cpp" ^
    "src\dllmain.cpp"
if errorlevel 1 goto :fail

link /nologo /DLL /OUT:"build\winmm.dll" /DEF:"src\winmm_proxy.def" ^
    "build\winmm_proxy_asm.obj" ^
    "build\buffer.obj" "build\hook.obj" "build\trampoline.obj" "build\hde64.obj" ^
    "build\imgui.obj" "build\imgui_draw.obj" "build\imgui_tables.obj" "build\imgui_widgets.obj" ^
    "build\imgui_impl_win32.obj" "build\imgui_impl_dx11.obj" ^
    "build\winmm_proxy.obj" ^
    "build\logger.obj" "build\game_api.obj" "build\sort_state.obj" ^
    "build\game_hooks.obj" "build\overlay_dx11.obj" "build\dllmain.obj" ^
    user32.lib gdi32.lib shlwapi.lib d3d11.lib dxgi.lib
if errorlevel 1 goto :fail

echo.
echo [SUCCESS] Stellaris Fleet Sort %VERSION% built: "%ROOT%build\winmm.dll"
dir "build\winmm.dll"
popd
endlocal
exit /b 0

:fail
popd
endlocal
exit /b 1
