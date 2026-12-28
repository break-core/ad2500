@echo off
rem Builds the assembler, the linker and the librarian into bin\
rem
rem     build.bat          32-bit and 64-bit programs
rem     build.bat x86      only the 32-bit ones, they run on every Windows
rem     build.bat x64      only the 64-bit ones

setlocal
cd /d "%~dp0"

rem A GCC unpacked next to this file works without touching the PATH
if exist "mingw64\bin\gcc.exe" set "PATH=%~dp0mingw64\bin;%PATH%"

set "MACHINES=%*"
if "%MACHINES%"=="" set "MACHINES=x86 x64"
for %%m in (%MACHINES%) do if not "%%m"=="x86" if not "%%m"=="x64" goto usage

for %%t in (gcc ld dlltool) do (
    where %%t >nul 2>nul
    if errorlevel 1 goto nogcc
)
gcc -dumpmachine | findstr /c:"x86_64-w64-mingw32" >nul
if errorlevel 1 goto nogcc

for %%m in (%MACHINES%) do (
    call :%%m
    call :machine %%m
    if errorlevel 1 goto failed
)

echo.
echo Done. The programs are in bin\
set "RESULT=0"
goto end

:usage
echo Usage: build.bat [x86] [x64]
set "RESULT=1"
goto end

:nogcc
echo This needs GCC for Windows, the 64-bit MinGW-w64 version.
echo Download one from https://winlibs.com and unpack it here, so that
echo mingw64\bin\gcc.exe is next to build.bat. Then run build.bat again.
set "RESULT=1"
goto end

:failed
echo.
echo The build failed. GCC has to be version 12 or newer. This one is:
gcc -dumpfullversion
set "RESULT=1"

:end
rem Keep the window open after a double click
echo %cmdcmdline% | findstr /i /c:"/c \"\"" >nul
if not errorlevel 1 pause
exit /b %RESULT%


rem The 32-bit programs shouldn't need anything newer than a Pentium
:x86
set "CC=-m32 -march=i586 -mstackrealign"
set "LD=-m i386pe -e _entry --subsystem console:5.1"
set "DLLTOOL=-m i386 -f --32 -k"
exit /b 0

:x64
set "CC=-m64"
set "LD=-m i386pep -e entry --subsystem console:5.2 --disable-high-entropy-va"
set "DLLTOOL=-m i386:x86-64"
exit /b 0


rem Builds all three programs for one machine
:machine
if not exist "bin\%1" mkdir "bin\%1"
if not exist "build\%1" mkdir "build\%1"
dlltool %DLLTOOL% -d port/runtime/kernel32-%1.def -l build/%1/libkernel32.a
if errorlevel 1 exit /b 1
for %%p in (m68k l68k lib) do (
    call :program %1 %%p
    if errorlevel 1 exit /b 1
)
exit /b 0


rem Compiles and links one program
:program
echo Building bin\%1\%2.exe
if not exist "build\%1\%2" mkdir "build\%1\%2"
pushd "build\%1\%2"
set "ROOT=../../.."

rem The old code depends on signed numbers that wrap around and on odd pointers
gcc -c -w -std=gnu17 -O1 %CC% -I%ROOT%/port/runtime ^
    -ffreestanding -fwrapv -fno-strict-aliasing -ftrivial-auto-var-init=zero ^
    -fno-stack-protector -mno-stack-arg-probe -fno-asynchronous-unwind-tables ^
    -fno-ident -fno-tree-loop-distribute-patterns ^
    %ROOT%/port/code/%2/*.c %ROOT%/port/runtime/*.c
if errorlevel 1 goto broken

ld %LD% -T %ROOT%/port/code/%2/link.ld -o %ROOT%/bin/%1/%2.exe -s ^
    --image-base 0x400000 --disable-dynamicbase --disable-reloc-section ^
    --no-insert-timestamp ^
    --stack 0x100000,0x40000 ../libkernel32.a
if errorlevel 1 goto broken
popd
if "%1"=="x64" call :low bin\%1\%2.exe
exit /b %errorlevel%

:broken
popd
exit /b 1

rem Pointers are 32 bits in the 64-bit programs too, so all memory has to be below 2 GB
rem Windows does that when a flag in the header is off, but ld can't turn it off
:low
powershell -NoProfile -Command "$ErrorActionPreference = 'Stop'; $file = Join-Path $pwd '%1'; $data = [IO.File]::ReadAllBytes($file); $at = [BitConverter]::ToInt32($data, 60) + 22; $data[$at] = $data[$at] -band 0xDF; [IO.File]::WriteAllBytes($file, $data)"
exit /b %errorlevel%
