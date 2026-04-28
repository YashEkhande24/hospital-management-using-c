QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = HospitalManagementGUI
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    addhospitaldialog.cpp \
    addpatientdialog.cpp

HEADERS += \
    mainwindow.h \
    addhospitaldialog.h \
    addpatientdialog.h

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
