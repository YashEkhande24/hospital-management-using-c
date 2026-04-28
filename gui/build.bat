@echo off
REM Hospital Management GUI - Build Script for Windows
REM This script will build the Qt application

echo ========================================
echo Hospital Management System - GUI Builder
echo ========================================
echo.

REM Check if qmake is available
where qmake >nul 2>nul
if %errorlevel% neq 0 (
    echo Searching for Qt installation...
    echo.
    
    REM Try common Qt installation paths
    if exist "C:\Qt\6.7\msvc2022_64\bin\qmake.exe" (
        echo Found Qt at C:\Qt\6.7\msvc2022_64\bin
        set PATH=C:\Qt\6.7\msvc2022_64\bin;%PATH%
        goto build
    )
    if exist "C:\Qt\6.7\msvc2019_64\bin\qmake.exe" (
        echo Found Qt at C:\Qt\6.7\msvc2019_64\bin
        set PATH=C:\Qt\6.7\msvc2019_64\bin;%PATH%
        goto build
    )
    if exist "C:\Qt\6.6\msvc2022_64\bin\qmake.exe" (
        echo Found Qt at C:\Qt\6.6\msvc2022_64\bin
        set PATH=C:\Qt\6.6\msvc2022_64\bin;%PATH%
        goto build
    )
    if exist "C:\Qt\6.6\msvc2019_64\bin\qmake.exe" (
        echo Found Qt at C:\Qt\6.6\msvc2019_64\bin
        set PATH=C:\Qt\6.6\msvc2019_64\bin;%PATH%
        goto build
    )
    if exist "C:\Qt\5.15\msvc2019_64\bin\qmake.exe" (
        echo Found Qt at C:\Qt\5.15\msvc2019_64\bin
        set PATH=C:\Qt\5.15\msvc2019_64\bin;%PATH%
        goto build
    )
    
    echo ERROR: Qt not found!
    echo.
    echo Qt is not installed. Please follow these steps:
    echo 1. Download Qt Creator from: https://www.qt.io/download-open-source
    echo 2. Run the installer
    echo 3. Install Qt 6.x ^(latest version^)
    echo 4. For compiler, choose: MSVC 2022 ^(64-bit^) or MSVC 2019 ^(64-bit^)
    echo 5. After installation completes (~30 minutes^), run this script again
    echo.
    echo Alternatively, use Qt Creator directly:
    echo 1. Open Qt Creator ^(installed with Qt^)
    echo 2. File =^> Open File or Project
    echo 3. Select: HospitalManagementGUI.pro
    echo 4. Click the green Run button
    echo.
    echo See INSTALL_QT.md for detailed instructions
    echo.
    pause
    exit /b 1
)

:build

echo [1/4] Found qmake: Running qmake...
qmake HospitalManagementGUI.pro
if %errorlevel% neq 0 (
    echo ERROR: qmake failed!
    pause
    exit /b 1
)

echo [2/4] Running nmake (compilation)...
nmake
if %errorlevel% neq 0 (
    echo ERROR: nmake failed!
    echo If you don't have nmake, try: nmake /F Makefile.Release
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo To run the application:
echo   HospitalManagementGUI.exe
echo.
pause
