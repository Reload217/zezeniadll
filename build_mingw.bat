@echo off
setlocal

echo Checking for MinGW (g++)...
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo g++ not found in PATH!
    echo Please install MinGW-w64 and ensure g++ is in your system PATH.
    echo You can download it from: https://www.msys2.org/ or https://sourceforge.net/projects/mingw-w64/
    pause
    exit /b 1
)

echo Compiling ZezeniaDLL with g++...
if not exist "bin" mkdir bin

g++ -shared -o bin/ZezeniaDLL.dll src/dllmain.cpp src/scanner.cpp -I src -static-libgcc -static-libstdc++ -Wl,--kill-at

if %ERRORLEVEL% EQU 0 (
    echo Build Successful! DLL is in bin\ZezeniaDLL.dll
) else (
    echo Build Failed!
)

endlocal
pause
