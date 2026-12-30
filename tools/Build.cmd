@echo off
setlocal
set "SOFTPC_FROM="
set "target=src"
if /i "%~1"=="test" set "target=test"
if /i "%~1"=="all" set "target=all"
if /i "%~1"=="%target%" shift /1
if "%~1"=="--from" (
    if "%~2"=="" exit /b 2
    set "SOFTPC_FROM=%~2"
    shift /1
    shift /1
)
if not "%~1"=="" if /i not "%~1"=="--no-pause" exit /b 2
if not "%~2"=="" exit /b 2
if "%target%"=="src" (
    call "%~dp0entry.cmd" build
) else if defined SOFTPC_FROM (
    call "%~dp0entry.cmd" package %target% --from "%SOFTPC_FROM%"
) else (
    call "%~dp0entry.cmd" package %target%
)
set "rc=%errorlevel%"
if "%~1"=="" pause
exit /b %rc%
