@echo off
chcp 65001 >nul
setlocal EnableExtensions

title Stellaris Fleet Sort v1.0.1 - 一键卸载程序

echo ========================================================================
echo   Stellaris Fleet Sort v1.0.1 - 安全卸载脚本
echo ========================================================================
echo.

rem 1. 自动从 Steam 注册表与 libraryfolders.vdf 探测 Stellaris 安装目录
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
goto :prompt_dir

:dir_ok
echo.
echo [目标目录] %GAME_DIR%

rem 2. 检查游戏是否正在运行
:check_running
tasklist /FI "IMAGENAME eq stellaris.exe" 2>nul | find /I "stellaris.exe" >nul
if errorlevel 1 goto :do_uninstall

echo.
echo [警告] 检测到 stellaris.exe 正在运行！
echo        请先关闭游戏后再卸载（运行期间 winmm.dll 被占用无法删除）。
set "RETRY="
set /p "RETRY=关闭游戏后按回车重试，或输入 Q 退出: "
if /I "%RETRY%"=="Q" exit /b 1
goto :check_running

rem 3. 仅安全删除插件文件与日志
:do_uninstall
echo.
if not exist "%GAME_DIR%\winmm.dll" goto :skip_dll
del /F /Q "%GAME_DIR%\winmm.dll"
if not exist "%GAME_DIR%\winmm.dll" goto :dll_deleted
echo [错误] 无法删除 winmm.dll，请确认游戏已完全关闭并以管理员身份重试。
echo.
pause
exit /b 1

:dll_deleted
echo [已删除] winmm.dll
goto :check_log

:skip_dll
echo [跳过] 未找到 winmm.dll（可能已卸载）

:check_log
if not exist "%GAME_DIR%\fleet_sort.log" goto :check_cfg
del /F /Q "%GAME_DIR%\fleet_sort.log"
echo [已删除] fleet_sort.log

rem 4. 询问是否清理个人排序配置
:check_cfg
set "HAS_CFG="
if exist "%GAME_DIR%\fleet_sort.ini" set "HAS_CFG=1"
if exist "%GAME_DIR%\fleet_sort_orders.ini" set "HAS_CFG=1"
if not defined HAS_CFG goto :done

echo.
set "DEL_CFG="
set /p "DEL_CFG=是否同时删除个人排序配置文件 (fleet_sort.ini / fleet_sort_orders.ini)? [y/N]: "
if /I not "%DEL_CFG%"=="Y" goto :keep_cfg

if exist "%GAME_DIR%\fleet_sort.ini" del /F /Q "%GAME_DIR%\fleet_sort.ini" && echo [已删除] fleet_sort.ini
if exist "%GAME_DIR%\fleet_sort_orders.ini" del /F /Q "%GAME_DIR%\fleet_sort_orders.ini" && echo [已删除] fleet_sort_orders.ini
goto :done

:keep_cfg
echo [已保留] 个人排序配置文件。

:done
echo.
echo ========================================================================
echo   [卸载完成] Stellaris Fleet Sort 已从游戏目录安全移除。
echo ========================================================================
echo.
pause
endlocal
