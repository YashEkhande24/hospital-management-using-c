# Easiest Way: Using Qt Creator (No Command Line)

## 3-Minute Setup

1. **Download Qt** (if not already installed)
   - Go to: https://www.qt.io/download-open-source
   - Click "Download the installer"
   - Run the installer and wait ~30 min for installation

2. **Open Qt Creator**
   - It's installed with Qt
   - You'll find it in your Start Menu as "Qt Creator"

3. **Open the Project**
   - In Qt Creator click: **File → Open File or Project**
   - Navigate to: `e:\Project\Hospital Management Using C++\gui\`
   - Select: `HospitalManagementGUI.pro`
   - Click **Open**

4. **Choose Your Qt Version**
   - A dialog appears asking to "Configure Project"
   - Select a Kit like "Desktop Qt 6.x MSVC2019 64bit" or "Desktop Qt 6.x MSVC2022 64bit"
   - Click **Configure Project**

5. **Build and Run**
   - Press **Ctrl+R** (or click the green ▶ play button at bottom left)
   - Wait for it to compile
   - The app will launch!

---

## What Happens

```
Qt Creator
├── Automatically downloads Qt components (Qt 6)
├── Detects your Visual Studio compiler
├── Builds the application
└── Runs HospitalManagementGUI.exe
```

You don't need to run any batch files or PowerShell scripts - Qt Creator handles everything!

---

## If You Get an Error

**"No valid kits found"**
- Install Visual Studio Build Tools: https://visualstudio.microsoft.com/downloads/
- Look for "Build Tools for Visual Studio 2022"
- Install with C++ workload
- Restart Qt Creator

**"Configuration failed"**
- Click "Tools → Options"
- Go to "Kits"
- Make sure you have at least one kit configured
- If empty, click "Auto-detect"

---

## Alternative: Command Line (After Qt is Installed)

If you prefer the terminal, run from PowerShell:

```powershell
cd "e:\Project\Hospital Management Using C++\gui"
.\build.ps1
.\HospitalManagementGUI.exe
```

Or from Command Prompt:

```cmd
cd "e:\Project\Hospital Management Using C++\gui"
build.bat
HospitalManagementGUI.exe
```

---

## Summary

| Step | Time | Action |
|------|------|--------|
| 1 | 30 min | Download & install Qt from qt.io |
| 2 | 1 min | Open Qt Creator |
| 3 | 30 sec | Open `HospitalManagementGUI.pro` |
| 4 | 1 min | Click build & run button |

**Total: ~32 minutes (mostly waiting for Qt to install)**

After that, building takes ~30 seconds!
