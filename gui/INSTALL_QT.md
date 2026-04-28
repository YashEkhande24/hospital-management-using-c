# Qt Installation & Setup Guide for Hospital Management GUI

## Quick Setup (5 minutes)

### Option 1: Online Installer (Recommended)

1. **Download Qt Creator with Qt 6:**
   - Go to https://www.qt.io/download-open-source
   - Click "Download the installer"
   - Run the installer

2. **During Installation:**
   - Select "Qt 6.x" (latest version)
   - Choose "Desktop" workload
   - If prompted for compiler, select **MSVC 2019 (64-bit)** or **MSVC 2022 (64-bit)**
   - Installation size: ~6-8 GB (be patient!)

3. **Installation takes ~30 minutes**

---

## After Qt is Installed

### Using Qt Creator (Easiest - No Command Line)

1. Open **Qt Creator** (will be in your Start Menu)
2. Click **File → Open File or Project**
3. Navigate to: `e:\Project\Hospital Management Using C++\gui\HospitalManagementGUI.pro`
4. Choose your Qt Kit (e.g., "Desktop Qt 6.x MSVC2019 64bit")
5. Click **Configure Project**
6. Press **Ctrl+R** or click the green play button ▶

**Done!** The app will build and run automatically.

---

## Command Line Setup (If You Prefer)

### For Windows PowerShell:

```powershell
# Add Qt to PATH (adjust version/compiler as needed)
# For Qt 6 with MSVC 2019:
$env:PATH += ";C:\Qt\6.7\msvc2019_64\bin"

# For Qt 6 with MSVC 2022:
$env:PATH += ";C:\Qt\6.7\msvc2022_64\bin"

# For Qt 5:
$env:PATH += ";C:\Qt\5.15\msvc2019_64\bin"

# Verify qmake is found
qmake --version

# Build the app
cd "e:\Project\Hospital Management Using C++\gui"
qmake HospitalManagementGUI.pro
nmake
HospitalManagementGUI.exe
```

### For Windows CMD:

```cmd
REM Add Qt to PATH
set PATH=C:\Qt\6.7\msvc2019_64\bin;%PATH%

REM Verify qmake
qmake --version

REM Build
cd "e:\Project\Hospital Management Using C++\gui"
qmake HospitalManagementGUI.pro
nmake
HospitalManagementGUI.exe
```

---

## Troubleshooting

### "nmake: command not found"
**Solution:** Run from **MSVC Developer Command Prompt** instead:
- Press Windows key
- Search: "MSVC Developer Command Prompt"
- Open it (select your Visual Studio version)
- Then run the build commands above

### "Can't find compiler"
**Solution:** Install Visual Studio Build Tools:
- Download: https://visualstudio.microsoft.com/downloads/
- Look for "Build Tools for Visual Studio 2022"
- Install with C++ workload

### Still getting errors?
Use Qt Creator instead - it handles all configuration automatically.

---

## Verify Installation

After installing Qt, run this to confirm everything works:

```powershell
qmake --version
```

Should output something like:
```
QMake version 3.1
Using Qt version 6.7.0
```

---

## Common Qt Installation Paths

| Installation | Path |
|---|---|
| Qt 6 MSVC 2019 | `C:\Qt\6.7\msvc2019_64\bin` |
| Qt 6 MSVC 2022 | `C:\Qt\6.7\msvc2022_64\bin` |
| Qt 5 MSVC 2019 | `C:\Qt\5.15\msvc2019_64\bin` |
| Qt Creator portable | Check its `bin` folder |

---

## Next Steps Once Qt is Ready

Run this automated script:

```powershell
cd "e:\Project\Hospital Management Using C++\gui"
.\build.ps1
.\HospitalManagementGUI.exe
```

---

## Need Help?

1. **Qt Official:** https://www.qt.io/
2. **Qt Documentation:** https://doc.qt.io/
3. **Stack Overflow:** Tag `qt` questions there
