@echo off
echo Building RasterBlaster (Windows)...

pushd "%~dp0"

cd src\build

C:\msys64\mingw32\bin\i686-w64-mingw32-gcc ^
    *.c win32\*.c ^
    -I. ^
    -O0 -pedantic -static -DFLEW_STATIC ^
    -o ..\..\bin\RasterBlaster.exe ^
    -lglew32 -lopengl32 -lgdi32 -lm

for %%A in (..\..\warnings.tmp) do if %%~zA gtr 0 (
    type ..\..\warnings.tmp
    echo.
    echo Warnings detected. Press any key to continue...
    pause >nul
)
del ..\..\warnings.tmp 2>nul

if %ERRORLEVEL% neq 0 (
    echo Build failed with error code %ERRORLEVEL%
    popd
    pause
    exit /b 1
)

cd ..\..

echo Build successful! Running...
start "" bin\RasterBlaster.exe

popd
echo RasterBlaster launched.

pause