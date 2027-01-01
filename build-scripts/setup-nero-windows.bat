REM Change to the directory with this script
PUSHD .
cd /D "%~dp0.."

REM Add Qt and MinGW to the environment variables.
set QTDIR=C:\Qt\6.12.1\mingw_64
for /d %%d in ("C:\Qt\Tools\mingw*_64") do set MINGW=%%~fd
set CMAKE_PATH=C:\Qt\Tools\CMake_64\bin
set NINJA_PATH=C:\Qt\Tools\Ninja
set PATH=%QTDIR%\bin;%MINGW%\bin;%CMAKE_PATH%;%NINJA_PATH%;%PATH%

echo "PATH=%PATH%"

REM Fetch the Qt MQTT submodule, which is pinned to the tag of the kit's Qt version, so a Qt bump moves it too
git submodule update --init deps/qtmqtt

REM Build and install Qt MQTT into the Qt kit
cd deps\qtmqtt
if exist build\ (
    rd /S /Q build
)
for %%c in (Release Debug) do (
    mkdir build\%%c
    pushd build\%%c
    call "%QTDIR%\bin\qt-cmake.bat" ..\.. -GNinja -DCMAKE_BUILD_TYPE=%%c -DCMAKE_INSTALL_PREFIX=%QTDIR% || exit /b 1
    ninja || exit /b 1
    ninja install || exit /b 1
    popd
)

REM Add Qt tools to the user PATH permanently, ahead of any older Qt kit an earlier setup added
set ADD=%QTDIR%\bin;%MINGW%\bin;%CMAKE_PATH%;%NINJA_PATH%
powershell -NoProfile -Command "$p=[Environment]::GetEnvironmentVariable('Path','User'); $new=@('%ADD%'.Split(';') | Where-Object { $_ -and (($p -split ';') -notcontains $_) }); if($new){ $p=($new -join ';') + ';' + ([string]$p).TrimStart(';') }; [Environment]::SetEnvironmentVariable('Path',$p,'User')"

REM Build NERO
call "%~dp0compile-qt-windows.bat"
if %errorlevel% neq 0 exit /b %errorlevel%

REM Dev-only WASM build for Playwright, from the WASM kit next to the desktop one; emsdk needs a real Python, not the Store alias
set QT_WASM=%QTDIR%\..\wasm_singlethread
set WASM_READY=0
where npm >nul 2>nul && python --version >nul 2>nul && if exist %QT_WASM%\ set WASM_READY=1
if %WASM_READY%==1 (
    call npm ci --prefix "%~dp0..\playwright" || exit /b 1
    call "%~dp0compile-qt-wasm.bat" || exit /b 1
) else (
    echo "Skipping the Playwright WASM build: needs the Qt WebAssembly (single-threaded) kit at %QT_WASM%, Node 20+, and Python 3"
)

echo "Setup complete. Restart Qt Creator to pick up the new PATH."

REM Return to the caller's directory.
POPD
