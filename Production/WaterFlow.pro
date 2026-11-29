QT       += core gui widgets sql
CONFIG   += c++17
TARGET    = WaterFlow
TEMPLATE  = app

SOURCES += \
    main.cpp \
    connection.cpp \
    mainwindow.cpp \
    lot.cpp \
    lotmodel.cpp \
    barchartwidget.cpp

HEADERS += \
    connection.h \
    mainwindow.h \
    lot.h \
    lotmodel.h \
    barchartwidget.h
