QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = texteditor
TEMPLATE = app
CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    jsonhighlighter.cpp

HEADERS += \
    mainwindow.h \
    jsonhighlighter.h

FORMS += \
    mainwindow.ui
