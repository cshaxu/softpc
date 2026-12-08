@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "build_result=1"
set "build_pause=1"
if /i "%~1"=="--no-pause" set "build_pause=0"
if not "%~1"=="" if /i not "%~1"=="--no-pause" goto usage
if not "%~2"=="" goto usage
pushd "%~dp0.."
if errorlevel 1 goto finish
for %%T in (cmake.exe ninja.exe ccache.exe gcc.exe i686-w64-mingw32-gcc.exe) do (
    where.exe %%T >nul 2>&1
    if errorlevel 1 (
        echo Missing required tool on PATH: %%T
        goto done
    )
)
set "tree_x86=build/.ninja/gcc-x86-release"
set "tree_x64=build/.ninja/gcc-x64-release"
call :build x86 "%tree_x86%"
if errorlevel 1 goto failed
call :build x64 "%tree_x64%"
if errorlevel 1 goto failed
cmake.exe "-DCANDIDATE32=%CD%/%tree_x86%/package/softpc32.exe" "-DCANDIDATE64=%CD%/%tree_x64%/package/softpc64.exe" "-DDEST=%CD%/assets/binary" "-DWORK=%CD%/build/publish-transaction" -P tools\Publish.cmake
set "build_result=%errorlevel%"
rd "%CD%\build\publish-transaction" 2>nul
if not "%build_result%"=="0" goto report_failure
set "build_result=0"
echo Published assets\binary\softpc32.exe and softpc64.exe.
goto done

:build
echo Building %1 candidate...
cmake.exe --preset ninja-ccache-gcc-%1-release -B "%~2"
if errorlevel 1 exit /b %errorlevel%
cmake.exe --build "%~2" --target softpcvm --parallel 8
exit /b %errorlevel%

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
