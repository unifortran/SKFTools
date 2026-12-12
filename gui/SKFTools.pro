QT += widgets

TEMPLATE = app
TARGET = SKFTools

CONFIG += c++17 release
CONFIG -= debug debug_and_release

# 可执行文件输出到项目根目录（与 WTSKFInterface_x64.dll、UKeySC.dll 同级）
DESTDIR = $$PWD/..

OBJECTS_DIR = $$OUT_PWD/build/obj
MOC_DIR = $$OUT_PWD/build/moc
RCC_DIR = $$OUT_PWD/build/rcc

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    skfapi.cpp

HEADERS += \
    mainwindow.h \
    skfapi.h \
    skfexports.h
