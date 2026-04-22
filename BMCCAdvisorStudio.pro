QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = BMCCAdvisorStudio

SOURCES += \
    qt/advisordata.cpp \
    qt/main.cpp \
    qt/mainwindow.cpp

HEADERS += \
    qt/advisordata.h \
    qt/mainwindow.h
