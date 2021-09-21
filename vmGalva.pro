#-------------------------------------------------
#
# Project created by QtCreator 2017-10-21T12:52:18
#
#-------------------------------------------------

QT       += core gui svg network serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets multimedia multimediawidgets network

QMAKE_CXXFLAGS += -Wno-implicit-function-declaration -Wno-deprecated-copy


TARGET = vmgalva
TEMPLATE = app
CONFIG += warn_on
RC_ICONS = res/icon.ico

CONFIG(debug,debug|release) {
        #DESTDIR = ../debug
        DEFINES += Q_DEBUG
}else{
        #DESTDIR = ../release
        DEFINES += Q_RELEASE
}


# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS


DEFINES += __PC__
# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TRANSLATIONS+= res/tran/en.ts
TRANSLATIONS+= res/tran/bg.ts

SOURCES += \
        main.cpp \
        mainwindow.cpp \
    line.cpp \
    common.cpp \
    crane.cpp \
    pool.cpp \
    package.cpp \
    svg.cpp \
    controlelement.cpp \
    Controller/Arduino/plcpc.cpp \
    mainwindowconfig.cpp \
    mainwindowcontrol.cpp \
    scenemarker.cpp \
    task.cpp \
    clock.cpp \
    arrow.cpp \
    dialogpooltime.cpp \
    dialogpin.cpp \
    label.cpp \
    dialogrootpass.cpp \
    logger.cpp \
    os.cpp \
    recipe.cpp \
    mainwindowdebug.cpp \
    manager.cpp \
    settings.cpp \
    formsimple.cpp \
    ethernet.cpp \
    Controller/Arduino/defines.cpp \
    Controller/Arduino/errors.cpp \
    Controller/Arduino/scom.cpp \
    Controller/Arduino/device.cpp \
    diranim.cpp \
    guitools.cpp \
    formmeasure.cpp \
    dialogname.cpp \
    packageholder.cpp \
    formbattery.cpp \
    dialoghelp.cpp \
    guiarrow.cpp \
    dialoglock.cpp \
    dialogconnecting.cpp \
    dialogrecipe.cpp \
    dialogmagnifier.cpp \
    formschedules.cpp \
    graphicsobjectblinker.cpp \
    dialogserialspy.cpp \
    netmanager.cpp \
    dialogpreview.cpp

HEADERS += \
        mainwindow.h \
    line.h \
    common.h \
    crane.h \
    pool.h \
    package.h \
    svg.h \
    controlelement.h \
    scenemarker.h \
    task.h \
    clock.h \
    arrow.h \
    dialogpooltime.h \
    dialogpin.h \
    label.h \
    dialogrootpass.h \
    logger.h \
    os.h \
    settings.h \
    recipe.h \
    manager.h \
    formsimple.h \
    ethernet.h \
    Controller/Arduino/plcpc.h \
    Controller/Arduino/device.h \
    diranim.h \
    guitools.h \
    formmeasure.h \
    dialogname.h \
    macros.h \
    packageholder.h \
    formbattery.h \
    testunit.h \
    dialoghelp.h \
    macros.h \
    guiarrow.h \
    dialoglock.h \
    dialogconnecting.h \
    dialogrecipe.h \
    schedule.h \
    dialogmagnifier.h \
    formschedules.h \
    graphicsobjectblinker.h \
    dialogserialspy.h \
    netmanager.h \
    dialogpreview.h

FORMS += \
        mainwindow.ui \
    dialogpooltime.ui \
    dialogpin.ui \
    dialogrootpass.ui \
    formsimple.ui \
    formmeasure.ui \
    dialogname.ui \
    formbattery.ui \
    dialoghelp.ui \
    guiarrow.ui \
    dialoglock.ui \
    dialogconnecting.ui \
    dialogrecipe.ui \
    dialogmagnifier.ui \
    formschedules.ui \
    dialogserialspy.ui \
    dialogpreview.ui

RESOURCES += \
    res.qrc \
    tr.qrc

DISTFILES += \
    install/build_package.sh \
    questions.txt \
    trash.txt \
    todo.txt \
    res/line.conf \
    readme.txt \
    res/splash/Kubuntu18.04/small/howto.txt \
    scripts/update.sh \
    scripts/update.sh \
    res/gui_arrow.png \
    res/move.png \
    res/wait.png \
    res/manifier_window.png \
    res/manifier_window.png \
    res/one_s.png \
    res/one.png \
    scripts/restore.sh
