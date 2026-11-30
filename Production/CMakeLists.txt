cmake_minimum_required(VERSION 3.16)
project(WaterFlow VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql SerialPort)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql SerialPort)

add_executable(WaterFlow
    main.cpp
    connection.cpp   connection.h
    arduino.cpp      arduino.h
    cuve.cpp         cuve.h
    mainwindow.cpp   mainwindow.h
    lot.cpp          lot.h
    lotmodel.cpp     lotmodel.h
    barchartwidget.cpp barchartwidget.h
)
target_link_libraries(WaterFlow PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::SerialPort)
