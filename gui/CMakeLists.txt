cmake_minimum_required(VERSION 3.16)
project(HospitalManagementGUI LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

# Install target
install(TARGETS HospitalManagementGUI DESTINATION bin)
