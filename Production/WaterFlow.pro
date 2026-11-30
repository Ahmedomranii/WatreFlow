QT       += core gui widgets sql serialport
CONFIG   += c++17
TARGET    = WaterFlow
TEMPLATE  = app

SOURCES += \
    main.cpp \
    connection.cpp \
    cuve.cpp \
    mainwindow.cpp \
    lot.cpp \
    lotmodel.cpp \
    barchartwidget.cpp

HEADERS += \
    connection.h \
    cuve.h \
    mainwindow.h \
    lot.h \
    lotmodel.h \
    barchartwidget.h
