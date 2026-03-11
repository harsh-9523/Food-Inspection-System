QT       += core gui
QT += quick virtualkeyboard
QT += widgets charts
LIBS += -lsqlite3

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    applicationmanager.cpp \
    cameraworker.cpp \
    dashboard.cpp \
    databasemanager.cpp \
    databaseworker.cpp \
    hardware.cpp \
    home.cpp \
    languagemanager.cpp \
    log.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    report.cpp \
    setting.cpp \
    workerthread.cpp \
    yolo_detector.cpp \
    image_saver.cpp

HEADERS += \
    applicationmanager.h \
    cameraworker.h \
    dashboard.h \
    databasemanager.h \
    databaseworker.h \
    hardware.h \
    home.h \
    languagemanager.h \
    log.h \
    login.h \
    mainwindow.h \
    report.h \
    setting.h \
    workerthread.h \
    yolo_detector.h \
    image_saver.h \
    config.h

FORMS += \
    applicationmanager.ui \
    dashboard.ui \
    hardware.ui \
    home.ui \
    log.ui \
    login.ui \
    mainwindow.ui \
    report.ui \
    setting.ui


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
CONFIG += link_pkgconfig
PKGCONFIG += opencv4

RESOURCES += \
    img.qrc

DISTFILES += \
    dashboard.qss \
    hardware.qss \
    home.qss \
    log.qss \
    login.qss \
    report.qss \
    setting.qss
    INCLUDEPATH += /home/manish-vala/onnxruntime-linux-x64-1.18.0/include

    LIBS += -L/home/manish-vala/onnxruntime-linux-x64-1.18.0/lib \
            -lonnxruntime
