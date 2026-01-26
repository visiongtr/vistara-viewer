cmake_minimum_required(VERSION 3.20)
project(VistaraViewer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(Vistara
    WIN32
    vistara.rc
    main.cpp
    mainwindow.h mainwindow.cpp
    imageview.h imageview.cpp
)


target_link_libraries(Vistara PRIVATE Qt6::Widgets)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

target_link_libraries(Vistara PRIVATE Qt6::Widgets Qt6::Network)
