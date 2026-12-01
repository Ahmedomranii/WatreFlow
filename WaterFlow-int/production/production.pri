# Module Production et gestion des stocks
QT += sql serialport
INCLUDEPATH += $$PWD

SOURCES += \
    $$PWD/production_page.cpp \
    $$PWD/lot.cpp \
    $$PWD/lotmodel.cpp \
    $$PWD/barchartwidget.cpp \
    $$PWD/cuve.cpp \
    $$PWD/arduino.cpp \
    $$PWD/animwidgets.cpp

HEADERS += \
    $$PWD/production_page.h \
    $$PWD/lot.h \
    $$PWD/lotmodel.h \
    $$PWD/barchartwidget.h \
    $$PWD/cuve.h \
    $$PWD/arduino.h \
    $$PWD/animwidgets.h
