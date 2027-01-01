QT       += core gui serialport

# Qt 6 下 QTextCodec 位于 Qt 5 Compat 模块（Qt 5 无需此模块）
greaterThan(QT_MAJOR_VERSION, 5): QT += core5compat

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

win32:msvc{
    QMAKE_CXXFLAGS += /source-charset:utf-8 /execution-charset:utf-8
}

SOURCES += \
    codetype.cpp \
    main.cpp \
    mainwidget.cpp \
    serial.cpp

HEADERS += \
    SerialInfo.h \
    codetype.h \
    mainwidget.h \
    serial.h

FORMS += \
    mainwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
