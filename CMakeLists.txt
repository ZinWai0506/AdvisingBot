cmake_minimum_required(VERSION 3.16)

project(BMCCAdvisorStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(BMCCAdvisorStudio
    qt/main.cpp
    qt/mainwindow.h
    qt/mainwindow.cpp
    qt/advisordata.h
    qt/advisordata.cpp
)

target_link_libraries(BMCCAdvisorStudio PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
