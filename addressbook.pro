QT       += core gui widgets sql

TARGET = addressbook
TEMPLATE = app

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    contactdialog.cpp \
    database.cpp

HEADERS += \
    mainwindow.h \
    contactdialog.h \
    database.h
