#-------------------------------------------------
#
# Project created by QtCreator 2018-10-26T21:45:23
#
#-------------------------------------------------

QT       += core gui sql charts printsupport widgets axcontainer serialport
QT       += sql network multimedia multimediawidgets charts printsupport widgets axcontainer serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
LIBS+= -LC:/testingSSL/OpenSSL-Win32
LIBS+= -LC:/testingSSL/OpenSSL-Win32/bin
LIBS+= -lssl32
TARGET = Atelier_Connexion
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
         arduino.cpp \
    atelier.cpp \
        client.cpp \
    employe.cpp \
    entrepot.cpp \
    fournisseurs.cpp \
        incendie.cpp \
        main.cpp \
        mainwindow.cpp \
    password.cpp \
        qrcode.cpp \
        connection.cpp \
    smtp.cpp \
    verification.cpp

HEADERS += \
    arduino.h \
    atelier.h \
    client.h \
    employe.h \
    entrepot.h \
    fournisseurs.h \
    mainwindow.h \
    password.h \
    qrcode.h \
    incendie.h \
    connection.h \
    smtp.h \
    verification.h

FORMS += \
    mainwindow.ui \
    incendie.ui \
    password.ui \
    verification.ui


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
