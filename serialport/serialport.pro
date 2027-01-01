QT += core gui

QT += serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    serial/serialmanager.cpp \
    serial/serialworker.cpp \
    widget.cpp

HEADERS += \
    serial/serialmanager.h \
    serial/serialworker.h \
    widget.h

FORMS += \
    widget.ui

TRANSLATIONS += \
    serialport_zh_CN.ts
CONFIG += lrelease embed_translations
# qmake 6.12 的 embed_translations 未把 .qm 列入构建依赖，这里显式补上，避免 rcc 先于 lrelease 执行
CONFIG(debug, debug|release) {
    PRE_TARGETDEPS += debug/serialport_zh_CN.qm
} else {
    PRE_TARGETDEPS += release/serialport_zh_CN.qm
}

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
