QT += core serialport network

QT -= gui

CONFIG += c++11

QMAKE_CXXFLAGS += -Wno-implicit-function-declaration

TARGET = vmGalvaController
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

CONFIG(debug,debug|release) {
        #DESTDIR = ../debug
        DEFINES += Q_DEBUG
}else{
        #DESTDIR = ../release
        DEFINES += Q_RELEASE
}


SOURCES += main.cpp \
    Arduino/crane.cpp \
    Arduino/simulator.cpp \
    Arduino/controller.cpp \
    Arduino/defines.cpp \
    Arduino/etherport.cpp \
    Arduino/plcpc.cpp \
    Arduino/logger.cpp \
    Arduino/serialport.cpp \
    Arduino/errors.cpp \
    Arduino/laserDimetix.cpp \
    Arduino/laserLidar.cpp \
    Arduino/laser.cpp \
    Arduino/scom.cpp \
    Arduino/device.cpp \
    Arduino/analog420.cpp \
    Arduino/sensorproximity.cpp \
    Arduino/laserLase.cpp \
    Arduino/relay.cpp \
    Arduino/tswitch.cpp \
    Arduino/controllerdebug.cpp

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += __PC__

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

HEADERS += \
    Arduino/main.h \
    Arduino/commands.h \
    Arduino/crane.h \
    Arduino/serialport.h \
    Arduino/simulator.h \
    Arduino/defines.h \
    Arduino/includes.h \
    Arduino/controller.h \
    Arduino/etherport.h \
    Arduino/plcpc.h \
    Arduino/scom.h \
    Arduino/logger.h \
    Arduino/errors.h \
    Arduino/laserDimetix.h \
    Arduino/laserLidar.h \
    Arduino/laser.h \
    Arduino/device.h \
    Arduino/analog420.h \
    Arduino/sensorproximity.h \
    Arduino/laserLase.h \
    Arduino/relay.h \
    Arduino/tswitch.h \
    Arduino/version.h

DISTFILES += \
    Arduino/trash.txt \
    Arduino/j1000h1.txt \
    Arduino/Readme.md
