QT       += core gui widgets svg

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = GasMonitoringSystem
TEMPLATE = app
CONFIG += c++17

SOURCES += \
    logindialog.cpp \
    main.cpp \
    mainwindow.cpp \
    customwidgets.cpp \
    modelinterface.cpp \
    modelmanager.cpp \
    overviewpage.cpp \
    datadisplaypage.cpp \
    devicepage.cpp \
    predictionpage.cpp \
    warningpage.cpp \
    zoomableimagewidget.cpp

HEADERS += \
    logindialog.h \
    mainwindow.h \
    customwidgets.h \
    modelinterface.h \
    modelmanager.h \
    overviewpage.h \
    datadisplaypage.h \
    devicepage.h \
    predictionpage.h \
    warningpage.h \
    zoomableimagewidget.h
