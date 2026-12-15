QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    analizadores.cpp \
    configuracion.cpp \
    editortexto.cpp \
    main.cpp \
    mainwindow.cpp \
    reloj.cpp \
    lexer.cpp \
    splash.cpp \
    syntaxhighlighter.cpp

HEADERS += \
    analizadores.h \
    configuracion.h \
    editortexto.h \
    mainwindow.h \
    reloj.h \
    splash.h \
    FlexLexer.h \
    syntaxhighlighter.h

FORMS += \
    configuracion.ui \
    mainwindow.ui \
    splash.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    Imagenes/SplashScreenV2.png

RESOURCES += \
    resources.qrc
