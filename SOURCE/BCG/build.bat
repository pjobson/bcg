@echo off
setlocal enabledelayedexpansion

echo =======================================
echo GW-BASIC to C17 Batch Compiler (MSVC)
echo Target: Strict C17
echo =======================================

:: Find MSVC installation path using vswhere
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [!] vswhere.exe not found. Please install Visual Studio.
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -property installationPath`) do (
    set "VS_INSTALL_DIR=%%i"
)

if "%VS_INSTALL_DIR%"=="" (
    echo [!] Visual Studio installation not found.
    exit /b 1
)

:: Call vcvars64.bat to set up the MSVC environment
set "VCVARS=%VS_INSTALL_DIR%\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (
    echo [!] vcvars64.bat not found at %VCVARS%
    exit /b 1
)

call "%VCVARS%"

:: Ensure the BINARY output directory exists
if not exist "..\..\BINARY\BCG" mkdir "..\..\BINARY\BCG"

:: Loop through every .c file in the current directory, excluding compat.c
for %%f in (*.c) do (
    if /I not "%%f"=="compat.c" (
        echo Compiling %%f...
        
        cl.exe /nologo /W4 /std:c17 /EHsc "%%f" compat.c /Fe"..\..\BINARY\BCG\%%~nf.exe" /Fd"..\..\BINARY\BCG\%%~nf.pdb"
        
        if errorlevel 1 (
            echo [!] Failed to compile %%f
        )
    )
)

:: Clean up intermediate objects
echo Cleaning up intermediate files...
del /Q *.obj
del /Q "..\..\BINARY\BCG\*.pdb"

echo Build process completed.
