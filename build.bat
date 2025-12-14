@echo off
setlocal

echo Finding MSVC Compiler...

REM Try to find vcvarsall.bat
set "VCVARSALL="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARSALL=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARSALL=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat"
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARSALL=C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat"

if "%VCVARSALL%"=="" (
    echo MSVC not found in standard locations.
    echo Please run this script from a Visual Studio Developer Command Prompt.
    echo OR edit this script to point to vcvarsall.bat
) else (
    echo Found vcvarsall.bat at: "%VCVARSALL%"
    call "%VCVARSALL%" x86
)

echo Compiling ZezeniaDLL...
if not exist "bin" mkdir bin

cl /LD /EHsc /O2 /I src src\dllmain.cpp src\scanner.cpp /Fe:bin\ZezeniaDLL.dll /link /PDB:bin\ZezeniaDLL.pdb

if %ERRORLEVEL% EQU 0 (
    echo Build Successful! DLL is in bin\ZezeniaDLL.dll
) else (
    echo Build Failed!
)

endlocal
pause
