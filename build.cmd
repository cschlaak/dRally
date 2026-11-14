@echo off
setlocal enabledelayedexpansion

rem Build dRally with CMake (CMakeLists.txt / CMakePresets.json) and MSVC, x64,
rem without needing a Developer Command Prompt. Uses cmake from PATH, or the
rem one that comes with Visual Studio (found with vswhere).
rem
rem   build.cmd [Release|Debug|ASan]     (default Release)
rem
rem Output, all in the game folder drally\ (next to the game files): Release
rem drally.exe, Debug drally-debug.exe, ASan (the Debug build with
rem AddressSanitizer) drally-asan.exe; the relay drrelay.exe (not with ASan).

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"

if /i "%CONFIG%"=="Release" (
    set "CONFIGURE=windows"
    set "BUILD=windows-release"
) else if /i "%CONFIG%"=="Debug" (
    set "CONFIGURE=windows"
    set "BUILD=windows-debug"
) else if /i "%CONFIG%"=="ASan" (
    set "CONFIGURE=windows-asan"
    set "BUILD=windows-asan"
) else (
    echo [build.cmd] Unknown configuration "%CONFIG%": use Release, Debug or ASan.
    exit /b 1
)

set "CMAKE="
for /f "delims=" %%i in ('where cmake 2^>nul') do if not defined CMAKE set "CMAKE=%%i"

rem vswhere: -products * also finds a Build Tools-only install, without the VS IDE
if not defined CMAKE (
    set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
    if exist "!VSWHERE!" (
        for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -prerelease -products * -property installationPath`) do (
            if exist "%%i\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" set "CMAKE=%%i\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
        )
    )
)

if not defined CMAKE (
    echo [build.cmd] No cmake found: install CMake, or the "C++ CMake tools for Windows" component of Visual Studio.
    exit /b 1
)

echo [build.cmd] Using CMake: "%CMAKE%"
echo [build.cmd] Configuration: %CONFIG%

pushd "%~dp0"
"%CMAKE%" --preset %CONFIGURE%
if errorlevel 1 (
    set "EXITCODE=1"
) else (
    "%CMAKE%" --build --preset %BUILD%
    set "EXITCODE=!ERRORLEVEL!"
)
popd

if %EXITCODE%==0 (
    if /i "%CONFIG%"=="ASan" (
        echo [build.cmd] Build succeeded. Output: %~dp0drally\drally-asan.exe
    ) else if /i "%CONFIG%"=="Debug" (
        echo [build.cmd] Build succeeded. Output: %~dp0drally\drally-debug.exe
    ) else (
        echo [build.cmd] Build succeeded. Output: %~dp0drally\drally.exe
    )
) else (
    echo [build.cmd] Build FAILED with exit code %EXITCODE%.
)

endlocal & exit /b %EXITCODE%
