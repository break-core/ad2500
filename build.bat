@echo off
rem Builds the assembler, the linker and the librarian into bin\
rem It only needs GCC. With CMake you can use CMakeLists.txt instead, on any system.

setlocal
cd /d "%~dp0"

rem A GCC unpacked next to this file works without touching the PATH
if exist "mingw64\bin\gcc.exe" set "PATH=%~dp0mingw64\bin;%PATH%"

where gcc >nul 2>nul
if errorlevel 1 goto nogcc

if not exist bin mkdir bin
for %%p in (m68k l68k lib) do (
    echo Building bin\%%p.exe
    gcc -std=c11 -O2 -Wall -Wextra -static -s -Iport/common -o bin/%%p.exe ^
        port/%%p/*.c port/common/buffer.c port/common/curses.c ^
        port/common/files.c port/common/platform_windows.c
    if errorlevel 1 goto failed
)

echo.
echo Done. The programs are in bin\
set "RESULT=0"
goto end

:nogcc
echo This needs GCC for Windows.
echo Download one from https://winlibs.com and unpack it here, so that
echo mingw64\bin\gcc.exe is next to build.bat. Then run build.bat again.
set "RESULT=1"
goto end

:failed
echo.
echo The build failed.
set "RESULT=1"

:end
rem Keep the window open after a double click
echo %cmdcmdline% | findstr /i /c:"/c \"\"" >nul
if not errorlevel 1 pause
exit /b %RESULT%
