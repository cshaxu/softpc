@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "build_result=1"
set "build_pause=1"
if /i "%~1"=="--no-pause" set "build_pause=0"
if not "%~1"=="" if /i not "%~1"=="--no-pause" goto usage
if not "%~2"=="" goto usage
pushd "%~dp0.."
if errorlevel 1 goto finish
for %%T in (cmake.exe ninja.exe ccache.exe i686-w64-mingw32-gcc.exe) do (
    where.exe %%T >nul 2>&1
    if errorlevel 1 (
        echo Missing required tool on PATH: %%T
        goto done
    )
)
cmake.exe --preset ninja-ccache-gcc-x86-release
if errorlevel 1 goto failed
cmake.exe --build --preset ninja-ccache-package-x86
if errorlevel 1 goto failed
cmake.exe "-DCANDIDATE32=%CD%/build/.ninja/gcc-x86-release/package/softpc32.exe" "-DDEST=%CD%/assets/binary" "-DWORK=%CD%/build/publish-transaction" -P tools\Publish.cmake
set "build_result=%errorlevel%"
rd "%CD%\build\publish-transaction" 2>nul
if not "%build_result%"=="0" goto report_failure
goto done

:failed
set "build_result=%errorlevel%"
:report_failure
echo Build or publication failed with exit code %build_result%.
:done
popd
goto finish
:usage
echo Usage: Build.cmd [--no-pause]
:finish
if "%build_pause%"=="1" pause
exit /b %build_result%
