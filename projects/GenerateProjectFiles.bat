@echo off
setlocal DisableDelayedExpansion
set "GENERATOR="
set "CONFIG="

for /f "usebackq tokens=1,* delims=|" %%A in (`powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "%~dp0FindProjectGenerator.ps1"`) do (
    set "CONFIG=%%A"
    set "GENERATOR=%%B"
)

if /i "%CONFIG%"=="ERROR" (
    echo Error: ProjectGenerator discovery could not be completed. 1>&2
    set "RESULT=1"
    goto finish
)
if /i "%CONFIG%"=="NONE" (
    echo Error: No viable Windows ProjectGenerator build found. 1>&2
    set "RESULT=1"
    goto finish
)
if not defined GENERATOR (
    echo Error: ProjectGenerator discovery returned no result. 1>&2
    set "RESULT=1"
    goto finish
)
if not exist "%~dp0%CONFIG%" (
    echo Error: Configuration "%~dp0%CONFIG%" not found. 1>&2
    set "RESULT=1"
    goto finish
)

for %%A in ("%GENERATOR%") do set "PATH=%%~dpA;%PATH%"
pushd "%~dp0.." || (
    echo Error: Unable to enter the repository root. 1>&2
    set "RESULT=1"
    goto finish
)
if not defined GUCEF_HOME set "GUCEF_HOME=%CD%"
echo Using ProjectGenerator: "%GENERATOR%"
echo Using configuration: "%~dp0%CONFIG%"
"%GENERATOR%" "*ConfigPath=%~dp0%CONFIG%*BootstrapConfigPath=%~dp0%CONFIG%*" %GUCEF_EXTRAPROJECTGENCMDS%
set "RESULT=%ERRORLEVEL%"
popd

:finish
if not defined NOPAUSE pause
exit /b %RESULT%
