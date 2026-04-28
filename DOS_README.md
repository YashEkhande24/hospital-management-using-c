# Hospital Management System - DOS Version (No Qt Required!)

Pure C++ console application with DOS-style graphics. No external dependencies!

## ✅ What You Need

**Option 1: Visual Studio (Easiest)**
- Download: https://visualstudio.microsoft.com/downloads/
- Choose: "Visual Studio Community" (FREE)
- Install with C++ workload

**Option 2: MinGW (g++)**
- Download: https://www.mingw-w64.org/
- Extract and add to PATH

**Option 3: Any C++ Compiler**
- MSVC, Clang, g++, etc. - any C++17 compiler works

## 🚀 Build & Run

### From Command Prompt (CMD):

```cmd
cd "Hospital Management Using C++"
build_dos.bat
hospitals_dos.exe
```

### From PowerShell:

```powershell
cd "Hospital Management Using C++"
.\build_dos.bat
.\hospitals_dos.exe
```

### Manual Compile (if build script fails):

**With MSVC:**
```cmd
cl.exe /EHsc hospitals_dos.cpp /link user32.lib kernel32.lib
hospitals_dos.exe
```

**With g++:**
```cmd
g++ -o hospitals_dos.exe hospitals_dos.cpp
hospitals_dos.exe
```

## 📋 Features

✓ Full DOS/Console interface with colored boxes
✓ Add hospitals with all details
✓ Add patients 
✓ View hospitals in formatted tables
✓ View patients
✓ Sort by name, rating, beds, or price
✓ Search hospitals by city
✓ Auto-save to `hospital_data.txt`
✓ No GUI framework needed - pure Windows API

## 🎨 What It Looks Like

```
╔════════════════════════════════════════════════╗
║     HOSPITAL MANAGEMENT SYSTEM            ║
╠════════════════════════════════════════════════╣
║ 1. Add Hospital Data                     ║
║ 2. Add Patient Data                      ║
║ 3. Print Hospital Data                   ║
║ 4. Print Patient Data                    ║
║ 5. Sort Hospitals by Name                ║
║ 6. Sort Hospitals by Rating              ║
║ 7. Sort Hospitals by Beds                ║
║ 8. Sort Hospitals by Price               ║
║ 9. Print Hospitals by City               ║
║ 0. Exit                                  ║
╚════════════════════════════════════════════════╝
Enter your choice: 
```

## 📂 Files

| File | Purpose |
|------|---------|
| `hospitals_dos.cpp` | Main DOS application source code |
| `build_dos.bat` | Build script (auto-detects compiler) |
| `hospital_data.txt` | Auto-created data file |

## 🔧 Troubleshooting

**"build_dos.bat" failed**
- Make sure you have a C++ compiler installed
- Try compiling manually: `cl.exe /EHsc hospitals_dos.cpp` (MSVC)
- Or: `g++ -o hospitals_dos.exe hospitals_dos.cpp` (MinGW)

**"cl.exe not found"**
- Run from "MSVC Developer Command Prompt" (search in Start menu)
- Or install Visual Studio properly

**"g++ not found"**
- Add MinGW to PATH
- Restart terminal after installing

**Application crashes**
- Make sure `hospital_data.txt` doesn't exist (it's created on first run)
- Check that folder has write permissions

## ✨ vs Qt Version

| Feature | DOS Version | Qt Version |
|---------|-------------|-----------|
| Compilation | Fast (10 sec) | Slow (5 min) |
| Dependencies | None | Needs Qt Framework |
| Compiler | Any C++17 | Needs MSVC/MinGW |
| Cost | Free | Free (open-source) |
| File Size | 500 KB | 20+ MB |
| Speed | Fast | Same |

## 💡 Just Works!

This is pure C++ using only Windows API. No frameworks, no dependencies, no licensing issues. Just compile and run!
