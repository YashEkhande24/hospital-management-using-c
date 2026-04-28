# Hospital Management System - DOS Version Build Script
# This script auto-detects your compiler and builds the application

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Hospital Management System - DOS Build" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Check for MSVC
$msvcExists = Get-Command cl.exe -ErrorAction SilentlyContinue
if ($msvcExists) {
    Write-Host "Found MSVC compiler" -ForegroundColor Green
    Write-Host "Compiling with MSVC..." -ForegroundColor Yellow
    
    cl.exe /EHsc hospitals_dos.cpp /link user32.lib kernel32.lib
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "========================================" -ForegroundColor Green
        Write-Host "Build successful!" -ForegroundColor Green
        Write-Host "========================================" -ForegroundColor Green
        Write-Host ""
        Write-Host "Run: .\hospitals_dos.exe" -ForegroundColor Yellow
        exit 0
    }
}

# Check for g++ (MinGW)
$gppExists = Get-Command g++.exe -ErrorAction SilentlyContinue
if ($gppExists) {
    Write-Host "Found g++ compiler (MinGW)" -ForegroundColor Green
    Write-Host "Compiling hospitals_dos.cpp..." -ForegroundColor Yellow
    Write-Host ""
    
    # Delete old exe
    if (Test-Path "hospitals_dos.exe") {
        Remove-Item "hospitals_dos.exe" -Force
    }
    
    # Compile
    g++.exe -o hospitals_dos.exe hospitals_dos.cpp -static-libgcc -static-libstdc++
    
    # Check if exe was created
    if (Test-Path "hospitals_dos.exe") {
        Write-Host ""
        Write-Host "========================================" -ForegroundColor Green
        Write-Host "Build successful!" -ForegroundColor Green
        Write-Host "========================================" -ForegroundColor Green
        Write-Host ""
        Write-Host "Run: .\hospitals_dos.exe" -ForegroundColor Yellow
        Write-Host ""
        exit 0
    } else {
        Write-Host "ERROR: Compilation failed - exe not created" -ForegroundColor Red
        Write-Host ""
        exit 1
    }
}

# No compiler found
Write-Host "ERROR: No C++ compiler found!" -ForegroundColor Red
Write-Host ""
Write-Host "Please install one of the following:" -ForegroundColor Yellow
Write-Host "1. Visual Studio Community (includes MSVC):" -ForegroundColor White
Write-Host "   https://visualstudio.microsoft.com/downloads/" -ForegroundColor Gray
Write-Host ""
Write-Host "2. MinGW (g++):" -ForegroundColor White
Write-Host "   https://www.mingw-w64.org/" -ForegroundColor Gray
Write-Host ""
Write-Host "Or compile manually with any C++17 compiler:" -ForegroundColor White
Write-Host "   g++ -o hospitals_dos.exe hospitals_dos.cpp" -ForegroundColor Gray
Write-Host ""
Read-Host "Press Enter to exit"
exit 1
