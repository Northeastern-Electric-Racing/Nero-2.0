PUSHD .
cd /D "%~dp0.."

for /d %%d in ("C:\Qt\Tools\mingw*_64") do set MINGW=%%~fd
set PATH=%MINGW%\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%

REM Emscripten must match the version the Qt 6.12.0 WASM kit was built with
set EMSDK_DIR=%USERPROFILE%\emsdk
if not exist "%EMSDK_DIR%\" git clone --depth 1 --branch 5.0.5 https://github.com/emscripten-core/emsdk.git "%EMSDK_DIR%"
REM An emsdk checkout older than this version doesn't list it, so move the checkout to the version's tag
findstr /l /c:"\"5.0.5\":" "%EMSDK_DIR%\emscripten-releases-tags.json" >nul || (git -C "%EMSDK_DIR%" fetch -q origin tag 5.0.5 && git -C "%EMSDK_DIR%" checkout -q 5.0.5) || exit /b 1
call "%EMSDK_DIR%\emsdk.bat" install 5.0.5 || exit /b 1
call "%EMSDK_DIR%\emsdk.bat" activate 5.0.5 >nul || exit /b 1
set EMSDK_QUIET=1
call "%EMSDK_DIR%\emsdk_env.bat"

REM Start from an empty build dir, since one configured for another Qt kit keeps using that kit
if exist NERODevelopment\build-wasm\ rd /S /Q NERODevelopment\build-wasm
call C:\Qt\6.12.0\wasm_singlethread\bin\qt-cmake.bat -S NERODevelopment -B NERODevelopment\build-wasm -GNinja -DCMAKE_BUILD_TYPE=Release "-DEMSDK_DIR=%EMSDK_DIR:\=/%" || exit /b 1
cmake --build NERODevelopment\build-wasm || exit /b 1

POPD
