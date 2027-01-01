PUSHD .
cd /D "%~dp0.."

for /d %%d in ("C:\Qt\Tools\mingw*_64") do set MINGW=%%~fd
set PATH=%MINGW%\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%

set QT_WASM=C:\Qt\6.12.1\wasm_singlethread
REM Use the Emscripten the Qt WASM kit was built with, which the kit records, since another version won't link
set EMSDK_VERSION=
for /f "tokens=3" %%v in ('findstr /b "QT_EMCC_VERSION" "%QT_WASM%\mkspecs\qconfig.pri"') do set EMSDK_VERSION=%%v
if not defined EMSDK_VERSION (echo No QT_EMCC_VERSION in %QT_WASM%\mkspecs\qconfig.pri & exit /b 1)
set EMSDK_DIR=%USERPROFILE%\emsdk
if not exist "%EMSDK_DIR%\" git clone --depth 1 --branch %EMSDK_VERSION% https://github.com/emscripten-core/emsdk.git "%EMSDK_DIR%"
REM An emsdk checkout older than this version doesn't list it, so move the checkout to the version's tag
findstr /l /c:"\"%EMSDK_VERSION%\":" "%EMSDK_DIR%\emscripten-releases-tags.json" >nul || (git -C "%EMSDK_DIR%" fetch -q origin tag %EMSDK_VERSION% && git -C "%EMSDK_DIR%" checkout -q %EMSDK_VERSION%) || exit /b 1
call "%EMSDK_DIR%\emsdk.bat" install %EMSDK_VERSION% || exit /b 1
call "%EMSDK_DIR%\emsdk.bat" activate %EMSDK_VERSION% >nul || exit /b 1
set EMSDK_QUIET=1
call "%EMSDK_DIR%\emsdk_env.bat"

REM Start from an empty build dir, since one configured for another Qt kit keeps using that kit
if exist NERODevelopment\build-wasm\ rd /S /Q NERODevelopment\build-wasm
call %QT_WASM%\bin\qt-cmake.bat -S NERODevelopment -B NERODevelopment\build-wasm -GNinja -DCMAKE_BUILD_TYPE=Release "-DEMSDK_DIR=%EMSDK_DIR:\=/%" || exit /b 1
cmake --build NERODevelopment\build-wasm || exit /b 1

POPD
