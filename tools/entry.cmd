@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0.." || exit /b 1
set "RUN_DIR=%CD%\build\run-%RANDOM%-%RANDOM%"
mkdir "%RUN_DIR%" || exit /b 1
>>"%RUN_DIR%\tools.log" echo Start %date% %time%
echo Evidence: %RUN_DIR%
set "KIT="
for /f "delims=" %%C in ('where.exe cmake.exe') do if not defined KIT call :pair "%%~dpC"
if not defined KIT (
    echo Required on PATH: Kitware CMake and CTest 4.4.1 in the same directory.
    goto failed
)
set "PATH=%KIT%;%PATH%"
set "CONFIGURE=ninja-ccache-gcc-x86-release"
if "%~1"=="delivery" for %%S in (test publish review commit push commit-push) do if "%~2"=="%%S" goto node
for %%T in (ninja.exe ccache.exe i686-w64-mingw32-gcc.exe) do (
    if "%%~$PATH:T"=="" goto failed
    >>"%RUN_DIR%\tools.log" echo "%%~$PATH:T"
    "%%~$PATH:T" --version >>"%RUN_DIR%\tools.log" || goto failed
)
if "%~1"=="build" goto product
:node
for %%T in (node.exe git.exe) do (
    if "%%~$PATH:T"=="" goto failed
    >>"%RUN_DIR%\tools.log" echo "%%~$PATH:T"
)
node.exe tools\qualify.mjs %*
goto finish
:product
>>"%RUN_DIR%\tools.log" echo Configure %time%
cmake.exe --preset %CONFIGURE% >"%RUN_DIR%\configure.log" 2>&1
if errorlevel 1 goto finish
if defined SOFTPC_FROM (
    cmake.exe --build --preset ninja-ccache-package-x86 --target app-softpc-check-inner >>"%RUN_DIR%\configure.log" 2>&1
    if errorlevel 1 goto finish
)
>>"%RUN_DIR%\tools.log" echo Compile %time%
cmake.exe --build --preset ninja-ccache-package-x86 --target app-softpc-publish-product >"%RUN_DIR%\build.log" 2>&1
:finish
set "rc=%errorlevel%"
if "%~1"=="build" (
    type "%RUN_DIR%\configure.log"
    if exist "%RUN_DIR%\build.log" type "%RUN_DIR%\build.log"
)
goto done
:failed
set "rc=1"
:done
>>"%RUN_DIR%\tools.log" echo End %date% %time%
>"%RUN_DIR%\exit" echo %rc%
popd
exit /b %rc%

:pair
for %%T in (cmake ctest) do (
    set "found="
    "%~1%%T.exe" --version >"%RUN_DIR%\version" 2>&1 || exit /b 1
    type "%RUN_DIR%\version" >>"%RUN_DIR%\tools.log"
    for /f "usebackq tokens=1-4" %%A in ("%RUN_DIR%\version") do if "%%A %%B %%C%%D"=="%%T version 4.4.1" set "found=yes"
    if not defined found exit /b 1
)
set "KIT=%~1"
>>"%RUN_DIR%\tools.log" echo %KIT%
exit /b 0
