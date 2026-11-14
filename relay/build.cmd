@echo off
setlocal

rem Builds drrelay.exe (the standalone network-game relay) with MSVC, next to
rem this script. Uses vswhere (ships with the VS Installer) to find the
rem compiler, like ..\build.cmd.

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [drrelay] Could not find vswhere.exe. Run this from a "Developer Command Prompt for VS":
    echo [drrelay]   cl /nologo /O2 /I ..\enet\include drrelay.c ..\src\net_relay.c ..\enet\*.c ws2_32.lib winmm.lib
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo [drrelay] No Visual Studio C++ toolset found.
    exit /b 1
)

set "PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer;%PATH%"
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

pushd "%~dp0"
cl /nologo /O2 /W3 /wd5287 /wd4005 /wd4996 /I ..\enet\include /Fe:drrelay.exe drrelay.c ..\src\net_relay.c ..\enet\*.c ws2_32.lib winmm.lib /link /SUBSYSTEM:CONSOLE
set "EXITCODE=%ERRORLEVEL%"
del /q *.obj 2>nul
popd

if %EXITCODE%==0 echo [drrelay] Built %~dp0drrelay.exe
exit /b %EXITCODE%
