@echo off
REM Hospital Management System - DOS Version Build Script
REM Compiles with g++ (MinGW) with various fallback options

echo ========================================
echo Hospital Management System - DOS Build
echo ========================================
echo.

REM Try g++ (MinGW)
where g++.exe >nul 2>nul
if %errorlevel% equ 0 (
    echo Found g++ compiler
    echo Compiling hospitals_dos.cpp...
    echo.
    
    REM Delete old exe if it exists
    if exist hospitals_dos.exe del hospitals_dos.exe
    
    REM Try compilation with minimal flags first
    echo Attempt 1: Standard compilation...
    g++.exe -o hospitals_dos.exe hospitals_dos.cpp 2>compile_error.log
    
    if exist hospitals_dos.exe (
        echo Success!
        goto build_success
    )
    
    echo Attempt 2: With optimization...
    g++.exe -O2 -o hospitals_dos.exe hospitals_dos.cpp 2>compile_error.log
    
    if exist hospitals_dos.exe (
        echo Success!
        goto build_success
    )
    
    echo Attempt 3: With -D flag...
    g++.exe -D_WIN32_WINNT=0x0601 -o hospitals_dos.exe hospitals_dos.cpp 2>compile_error.log
    
    if exist hospitals_dos.exe (
        echo Success!
        goto build_success
    )
    
    echo.
    echo ERROR: All compilation attempts failed!
    echo.
    echo Compilation error details:
    type compile_error.log
    echo.
    echo Your MinGW version (6.3.0) may be too old or have issues.
    echo.
    echo Workarounds:
    echo 1. Install Visual Studio Community (free): https://visualstudio.microsoft.com/
    echo 2. Install MinGW-w64 (newer, recommended): https://www.mingw-w64.org/
    echo 3. Use an online compiler: https://www.onlinegdb.com/
    echo.
    pause
    exit /b 1
)

REM No compiler found
echo ERROR: g++ compiler not found!
echo.
echo Please install MinGW from: https://www.mingw-w64.org/
echo Or use Visual Studio Community (includes MSVC): https://visualstudio.microsoft.com/
echo.
pause
exit /b 1

:build_success
echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo Run: hospitals_dos.exe
echo.
del compile_error.log 2>nul
pause
exit /b 0
echo Or use an online compiler like:
echo    https://www.onlinegdb.com/
echo.
pause
exit /b 1
