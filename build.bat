@echo off
setlocal EnableDelayedExpansion

set DBG=0
set CLEAN=0
set HELP=0
set PREVBLD=0
set CONFIRM=n

:parse_args
if "%1"=="" goto :done_parse
if /i "%1"=="/dbg" set DBG=1
if /i "%1"=="/clean" set CLEAN=1
if /i "%1"=="/help" set HELP=1

if /i not "%1"=="/dbg" if /i not "%1"=="/clean" if /i not "%1"=="/help" (
    echo Unknown option: %1.
    goto :fail
)

shift
goto :parse_args
:done_parse

if %HELP%==1 (
    echo MicroChat Build Environment
    echo This script is used to build MicroChat.
    echo.
    echo Supported arguments:
    echo build.bat [/help] [/clean] [/dbg]
    echo.
    echo /help  - Show this help.
    echo /clean - Delete existing compiled files.
    echo /dbg   - Embed debug symbols, debug menu and do not optimize code.
    goto :success
)

echo Build args: Clean = %CLEAN%, Debug = %DBG%.
echo.

if %CLEAN%==1 (
    echo Deleting previous build files...
    
    for %%F in (microchat.exe microchat_dbg.exe servconn.o) do (
        if exist "%%F" del /f /q "%%F"
    )
    
    echo Done.
    goto :success
)

for %%F in (microchat.exe microchat_dbg.exe servconn.o) do (
    if exist "%%F" set PREVBLD=1
)

if %PREVBLD%==1 (
    echo Warning! Previous build files have been detected.
    set /p "CONFIRM=Continue without cleaning? (Y/N): "

    if /i not "!CONFIRM!"=="y" (
        echo Build cancelled.
        goto :success
    )
    echo.
)

echo Building dialog...
windres -c 65001 --target=pe-i386 servconn.rc -o servconn.o
if %errorlevel% neq 0 (
    echo Error: Building dialog failed.
    goto :fail
)

echo Dialog built successfully.

echo Compiling MicroChat...
if %DBG%==1 (
    echo Build type: Debug.
    gcc main.c network.c ui.c utils.c servconn.o debug.c -o microchat_dbg.exe -m32 -lgdi32 -lws2_32 -lcomctl32 -lpsapi -mwindows -Wall -Wextra -municode -D_DEBUG -Wl,--gc-sections 

    if errorlevel 1 (
        echo Error: Failed to build microchat_dbg.exe
        goto :fail
    )

    echo Build successful: microchat_dbg.exe ^(debug^)
    goto :success
)

gcc main.c network.c ui.c utils.c servconn.o debug.c -o microchat.exe -m32 -lgdi32 -lws2_32 -lcomctl32 -mwindows -Os -s -ffunction-sections -fdata-sections -Wl,--gc-sections -Wall -Wextra -municode -Wl,--gc-sections -Wl,--subsystem,windows:5.0
if errorlevel 1 (
    echo Error: Failed to build microchat.exe
    goto :fail
)

echo Build successful: microchat.exe
echo.
echo SHA256:
certutil -hashfile microchat.exe SHA256

goto :success

:fail
endlocal
exit /b 1

:success
endlocal
exit /b 0