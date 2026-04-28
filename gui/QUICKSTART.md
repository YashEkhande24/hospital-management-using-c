# Quick Start Guide - Hospital Management GUI

## What's Been Created

Your Hospital Management System console application has been converted to a modern, professional GUI application using **Qt 6** (or Qt 5.15+).

## New Location

All GUI files are in: `Hospital Management Using C++/gui/`

## Quick Start (3 Steps)

### Step 1: Set Up Qt Path (One-time)

If Qt isn't in your system PATH, add it by opening PowerShell and running:

```powershell
# For Qt 6 with MSVC (adjust path as needed)
$env:PATH += ";C:\Qt\6.x\msvc2019_64\bin"

# For Qt 5
$env:PATH += ";C:\Qt\5.15\msvc2019_64\bin"
```

### Step 2: Build the Application

Navigate to the GUI folder and build:

**Option A: Using build script (easiest)**
```cmd
cd "Hospital Management Using C++\gui"
build.bat
```

**Option B: Using PowerShell**
```powershell
cd "Hospital Management Using C++\gui"
.\build.ps1
```

**Option C: Using Qt Creator**
- Open Qt Creator
- File → Open File or Project
- Select `HospitalManagementGUI.pro`
- Click the green Run button

### Step 3: Run the Application

```cmd
HospitalManagementGUI.exe
```

## What's Different from Console Version

| Feature | Console | GUI |
|---------|---------|-----|
| Input | Text-based prompts | Dialog windows |
| Display | Colored console text | Professional tables |
| Speed | Slow console output | Instant display |
| Sorting | Rebuilds table | Instant |
| Navigation | Menu-based | Button-based |
| Data Save | Manual via menu | Auto-save on add |

## Key Features

✓ Add/view hospitals in a clean table
✓ Add/view patients with visual layout
✓ Sort by name, rating, beds, or price
✓ Search hospitals by city
✓ Data auto-saves to `hospital_data.txt`
✓ File menu for manual save/load
✓ Professional Windows UI

## If Build Fails

### "qmake: command not found"
- Install Qt from https://www.qt.io/download
- Or add Qt bin folder to PATH
- Or use Qt Creator instead

### "nmake not found"
- Run from **MSVC Developer Command Prompt** instead of regular CMD
- Or use Qt Creator

### File Errors
- Make sure all .cpp, .h files are in the same folder
- Don't move files around after running qmake

## Folder Structure

```
gui/
├── main.cpp                 - Entry point
├── mainwindow.h/.cpp        - Main window
├── addhospitaldialog.h/.cpp - Add hospital window
├── addpatientdialog.h/.cpp  - Add patient window
├── HospitalManagementGUI.pro - Qt project config
├── CMakeLists.txt           - CMake config (alternative)
├── build.bat                - Auto-build script
├── build.ps1                - PowerShell build script
├── README.md                - Full documentation
└── hospital_data.txt        - Saved data (created at runtime)
```

## Still Stuck?

1. Check your Qt installation:
   ```cmd
   qmake --version
   ```

2. Try rebuilding with clean output:
   ```cmd
   nmake clean
   qmake HospitalManagementGUI.pro
   nmake
   ```

3. Use Qt Creator - it handles all platform configuration automatically

## Questions?

See `README.md` for detailed documentation on all features and troubleshooting.
