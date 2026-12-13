@echo off
chcp 65001 >nul
setlocal EnableExtensions

title Stellaris Fleet Sort v1.0.1 - 一键安装程序

echo ========================================================================
echo   Stellaris Fleet Sort v1.0.1 - 一键安装脚本 (winmm.dll)
echo   适用版本: Stellaris Corona Borealis v4.6.2 (9281)
echo ========================================================================
echo.

rem 1. 查找 winmm.dll（优先同目录，其次 ..\build\）
set "SRC_DLL="
if exist "%~dp0winmm.dll" set "SRC_DLL=%~dp0winmm.dll"
if not defined SRC_DLL if exist "%~dp0..\build\winmm.dll" for %%I in ("%~dp0..\build\winmm.dll") do set "SRC_DLL=%%~fI"

if defined SRC_DLL goto :dll_found
echo [错误] 未找到 winmm.dll！
echo        请先将压缩包完整解压后再运行 install.bat，或先运行 build.bat 编译。
echo.
pause
exit /b 1

:dll_found
echo [源文件] %SRC_DLL%
echo.

rem 2. 自动从 Steam 注册表与 libraryfolders.vdf 探测 Stellaris 安装目录
echo 正在自动探测 Steam 群星 (Stellaris) 安装目录...
set "GAME_DIR="
for /f "usebackq delims=" %%D in (`powershell -NoProfile -ExecutionPolicy Bypass -Command "[Console]::OutputEncoding=[Text.Encoding]::UTF8; $q=[char]34; $roots=@(); foreach($k in 'HKCU:\Software\Valve\Steam','HKLM:\SOFTWARE\WOW6432Node\Valve\Steam','HKLM:\SOFTWARE\Valve\Steam'){ if(Test-Path $k){ $p=Get-ItemProperty $k; if($p.SteamPath){$roots+=$p.SteamPath}; if($p.InstallPath){$roots+=$p.InstallPath} } }; $libs=@(); foreach($r in $roots){ $libs+=$r; $vdf=Join-Path $r 'steamapps\libraryfolders.vdf'; if(Test-Path $vdf){ $pat=$q+'path'+$q+'\s+'+$q+'([^'+$q+']+)'+$q; foreach($m in [regex]::Matches((Get-Content $vdf -Raw), $pat)){ $libs+=$m.Groups[1].Value.Replace('\\','\') } } }; foreach($l in $libs){ $d=Join-Path $l 'steamapps\common\Stellaris'; if(Test-Path (Join-Path $d 'stellaris.exe')){ Write-Output $d; break } }"`) do if not defined GAME_DIR set "GAME_DIR=%%D"

if defined GAME_DIR goto :confirm_dir

echo [提示] 未能自动探测到 Stellaris 安装目录。
goto :prompt_dir

:confirm_dir
echo [已探测到游戏目录] %GAME_DIR%
echo.
set "USER_DIR="
set /p "USER_DIR=按回车直接使用该目录，或拖入/粘贴其他游戏根目录路径: "
if defined USER_DIR set "GAME_DIR=%USER_DIR%"
goto :validate_dir

:prompt_dir
echo.
set "GAME_DIR="
set /p "GAME_DIR=请拖入或粘贴 Stellaris 游戏根目录（包含 stellaris.exe 的文件夹）: "

:validate_dir
if not defined GAME_DIR (
    echo [错误] 未输入路径，请重试。
    goto :prompt_dir
)
set "GAME_DIR=%GAME_DIR:"=%"
if "%GAME_DIR:~-1%"=="\" set "GAME_DIR=%GAME_DIR:~0,-1%"

if exist "%GAME_DIR%\stellaris.exe" goto :dir_ok
echo.
echo [错误] 该目录下未找到 stellaris.exe:
echo        %GAME_DIR%
echo        请确认路径为群星游戏根目录（而非 mod 或文档目录）。
goto :prompt_dir

:dir_ok
echo.
echo [目标目录] %GAME_DIR%

rem 3. 检查游戏是否正在运行
:check_running
tasklist /FI "IMAGENAME eq stellaris.exe" 2>nul | find /I "stellaris.exe" >nul
if errorlevel 1 goto :do_install

echo.
echo [警告] 检测到 stellaris.exe 正在运行！
echo        请先关闭游戏，再继续安装（否则 winmm.dll 可能被占用或无法立即生效）。
set "RETRY="
set /p "RETRY=关闭游戏后按回车重试，或输入 Q 退出: "
if /I "%RETRY%"=="Q" exit /b 1
goto :check_running

rem 4. 拷贝 winmm.dll
:do_install
echo.
echo 正在复制 winmm.dll 到游戏根目录...
copy /Y "%SRC_DLL%" "%GAME_DIR%\winmm.dll" >nul
if not errorlevel 1 goto :install_ok
echo [错误] 复制失败！请检查目录写入权限或右键以管理员身份运行本脚本。
echo.
pause
exit /b 1

:install_ok
echo.
echo ========================================================================
echo   [安装成功] winmm.dll 已安装至:
echo   %GAME_DIR%\winmm.dll
echo ========================================================================
echo.
echo 使用提示:
echo   1. 请确保游戏以默认的 DirectX 11 模式启动。
echo   2. 进入游戏对局后，右侧大纲「舰船」标题栏刷新图标旁会出现排序悬浮按钮。
echo   3. 左键点击按钮或按 [Alt + F] 展开/收起排序面板；右键点击按钮快速切换模式。
echo   4. 快捷键: [Ctrl+Shift+S] 循环模式 / [Alt+↑↓] 微调选中舰队 / [Alt+Home/End] 置顶置底。
echo   5. 可查看游戏根目录生成的 fleet_sort.log 确认 Hook 与 DX11 渲染状态。
echo.
echo 如需卸载，运行同目录下的 uninstall.bat 或直接删除游戏根目录的 winmm.dll 即可。
echo.
pause
endlocal
