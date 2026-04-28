# Hospital Management System GUI - PowerShell Build Script

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Hospital Management System - GUI Builder" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Function to find Qt installation
function Find-QtPath {
    Write-Host "Searching for Qt installation..." -ForegroundColor Yellow
    
    # Common Qt installation paths
    $commonPaths = @(
        "C:\Qt\6.7\msvc2022_64\bin",
        "C:\Qt\6.7\msvc2019_64\bin",
        "C:\Qt\6.6\msvc2022_64\bin",
        "C:\Qt\6.6\msvc2019_64\bin",
        "C:\Qt\6.5\msvc2022_64\bin",
        "C:\Qt\6.5\msvc2019_64\bin",
        "C:\Qt\5.15\msvc2019_64\bin",
        "C:\Qt\5.15\msvc2017_64\bin",
        "C:\Qt\5.14\msvc2019_64\bin"
    )
    
    foreach ($path in $commonPaths) {
        if (Test-Path "$path\qmake.exe") {
            Write-Host "Found Qt at: $path" -ForegroundColor Green
            return $path
        }
    }
    
    return $null
}

# Check if qmake exists in PATH
$qmakeExists = Get-Command qmake -ErrorAction SilentlyContinue
$qtPath = $null

if ($qmakeExists) {
    Write-Host "qmake found in PATH" -ForegroundColor Green
} else {
    Write-Host "qmake not found in PATH, searching for Qt..." -ForegroundColor Yellow
    $qtPath = Find-QtPath
    
    if ($qtPath) {
        Write-Host "Adding Qt to PATH: $qtPath" -ForegroundColor Green
        $env:PATH = "$qtPath;$env:PATH"
    } else {
        Write-Host ""
        Write-Host "ERROR: Qt not found!" -ForegroundColor Red
        Write-Host ""
        Write-Host "Qt is not installed. Please follow these steps:" -ForegroundColor Yellow
        Write-Host "1. Download Qt Creator from: https://www.qt.io/download-open-source" -ForegroundColor White
        Write-Host "2. Run the installer" -ForegroundColor White
        Write-Host "3. Install Qt 6.x (latest version)" -ForegroundColor White
        Write-Host "4. For compiler, choose: MSVC 2022 (64-bit) or MSVC 2019 (64-bit)" -ForegroundColor White
        Write-Host "5. After installation completes (~30 min), run this script again" -ForegroundColor White
        Write-Host ""
        Write-Host "Or, use Qt Creator directly:" -ForegroundColor Yellow
        Write-Host "1. Open Qt Creator (installed with Qt)" -ForegroundColor White
        Write-Host "2. File → Open File or Project" -ForegroundColor White
        Write-Host "3. Select: HospitalManagementGUI.pro" -ForegroundColor White
        Write-Host "4. Press Ctrl+R to run" -ForegroundColor White
        Write-Host ""
        Write-Host "See INSTALL_QT.md for detailed instructions" -ForegroundColor Cyan
        Write-Host ""
        Read-Host "Press Enter to exit"
        exit 1
    }
}

Write-Host "[1/3] Running qmake..." -ForegroundColor Green
qmake HospitalManagementGUI.pro
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: qmake failed!" -ForegroundColor Red
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host "[2/3] Compiling with nmake..." -ForegroundColor Green
nmake
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: nmake failed!" -ForegroundColor Red
    Write-Host "Try running from MSVC Developer Command Prompt" -ForegroundColor Yellow
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Green
Write-Host "Build completed successfully!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""
Write-Host "To run the application:" -ForegroundColor Cyan
Write-Host "  .\HospitalManagementGUI.exe" -ForegroundColor Yellow
Write-Host ""
Read-Host "Press Enter to exit"
