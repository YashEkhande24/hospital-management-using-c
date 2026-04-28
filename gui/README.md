# Hospital Management System - GUI Application

A modern Qt-based GUI application for managing hospitals and patients.

## Features

- **Add Hospitals**: Add new hospital records with details like name, location, beds, rating, contact, doctor name, and price
- **Add Patients**: Register patient information and assign them to hospitals
- **View Data**: Display hospitals and patients in organized table views
- **Sort Functionality**: 
  - Sort hospitals by name
  - Sort hospitals by rating
  - Sort hospitals by available beds
  - Sort hospitals by price
- **Search by City**: Filter hospitals by location
- **Data Persistence**: Automatically saves and loads data from file

## Requirements

- Qt 5.15+ or Qt 6.x
- C++17 or later
- CMake or Qt Creator (for building)

## Installation

### Option 1: Using Qt Creator (Easiest)

1. Open Qt Creator
2. Click **File → Open File or Project**
3. Select `HospitalManagementGUI.pro` from the gui folder
4. Select a Qt Kit (e.g., Desktop Qt 6.x MSVC2019)
5. Click **Configure Project**
6. Press **Ctrl+R** to run or click the green play button

### Option 2: Command Line (Windows CMD/PowerShell)

1. Navigate to the gui folder:
```cmd
cd "e:\Project\Hospital Management Using C++\gui"
```

2. Run qmake to generate build files:
```cmd
qmake HospitalManagementGUI.pro
```

3. Build using nmake (for MSVC) or mingw32-make (for MinGW):
```cmd
nmake
```

4. Run the application:
```cmd
HospitalManagementGUI.exe
```

### Option 3: Using CMake

Create a `CMakeLists.txt` in the gui folder:

```cmake
cmake_minimum_required(VERSION 3.16)
project(HospitalManagementGUI LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

add_executable(HospitalManagementGUI
    main.cpp
    mainwindow.cpp
    mainwindow.h
    addhospitaldialog.cpp
    addhospitaldialog.h
    addpatientdialog.cpp
    addpatientdialog.h
)

target_link_libraries(HospitalManagementGUI
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
```

Then build:
```cmd
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Usage

1. **View Hospitals**: Click "View Hospitals" to see all registered hospitals
2. **Add Hospital**: Click "Add Hospital" and fill in the hospital details
3. **Sort Hospitals**: Use the sort buttons to organize by name, rating, beds, or price
4. **Search by City**: Enter a city name and click "Search" to filter hospitals
5. **View Patients**: Click "View Patients" to see registered patients
6. **Add Patient**: Click "Add Patient" and enter patient information
7. **Save/Load Data**: Use File menu to manually save or load data

## File Structure

```
gui/
├── main.cpp                      # Application entry point
├── mainwindow.h/.cpp             # Main application window
├── addhospitaldialog.h/.cpp      # Dialog for adding hospitals
├── addpatientdialog.h/.cpp       # Dialog for adding patients
├── HospitalManagementGUI.pro     # Qt project file
└── hospital_data.txt             # Auto-saved hospital data
```

## Data Storage

Hospital data is automatically saved to `hospital_data.txt` in CSV format. Each line contains:
```
HospitalName,Location,AvailableBeds,Rating,Contact,DoctorName,Price
```

## Troubleshooting

### "Qt not found" error
- Make sure Qt is installed correctly
- Add Qt bin folder to your PATH environment variable
- Or use Qt Creator to build and run

### Application won't start
- Check that all .h and .cpp files are in the same folder
- Verify the .pro file is configured correctly
- Try rebuilding: **Build → Rebuild All**

### Data not saving
- Ensure the application has write permissions in the folder
- Check that `hospital_data.txt` exists or can be created

## Building from Console (Quick Reference)

```cmd
cd "your\path\Hospital Management Using C++\gui"
qmake HospitalManagementGUI.pro
nmake
HospitalManagementGUI.exe
```

## License

This is a student project for learning purposes.
