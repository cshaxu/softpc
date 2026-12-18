@echo off
setlocal
if not "%~1"=="" if /i not "%~1"=="--no-pause" exit /b 2
if not "%~2"=="" exit /b 2
call "%~dp0entry.cmd" build
set "rc=%errorlevel%"
if "%~1"=="" pause
exit /b %rc%
