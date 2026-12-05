QT       += core gui widgets sql
CONFIG   += c++17

TARGET = COMP3000Project
TEMPLATE = app

SOURCES += \
    readypickupcontrol.cpp \
    viewreadypickup.cpp \
    database.cpp \
    ingredient.cpp \
    main.cpp \
    mainwindow.cpp \
    loginwidget.cpp \
    managemenu.cpp \
    managercontrol.cpp \
    pickupordercontrol.cpp \
    placeorder.cpp \
    placeordercontrol.cpp \
    rolehomewidget.cpp \
    userdao.cpp \
    useridentificationcontrol.cpp \
    systemdata.cpp \
    defaultdata.cpp \
    user.cpp \
    customer.cpp \
    menu.cpp \
    menuitem.cpp \
    order.cpp \
    orderhistory.cpp \
    orderqueue.cpp \
    viewmenu.cpp \
    featurepage.cpp \
    dashboardcontrol.cpp \
    viewdashboard.cpp \
    viewqueuecontrol.cpp \
    viewqueue.cpp \
    completeorder.cpp \
    vieworderdetails.cpp \
    cancelordercontrol.cpp \
    orderdao.cpp

HEADERS += \
    readypickupcontrol.h \
    viewreadypickup.h \
    database.h \
    ingredient.h \
    mainwindow.h \
    loginwidget.h \
    managemenu.h \
    managercontrol.h \
    pickupordercontrol.h \
    placeorder.h \
    placeordercontrol.h \
    rolehomewidget.h \
    userdao.h \
    useridentificationcontrol.h \
    systemdata.h \
    defaultdata.h \
    user.h \
    staff.h \
    customer.h \
    menu.h \
    menuitem.h \
    order.h \
    orderhistory.h \
    orderqueue.h \
    viewmenu.h \
    featurepage.h \
    dashboardcontrol.h \
    viewdashboard.h \
    viewqueuecontrol.h \
    viewqueue.h \
    completeorder.h \
    vieworderdetails.h \
    cancelordercontrol.h \
    orderdao.h

FORMS += \
    PlaceOrder.ui \
    ViewMenu.ui

copydb.commands = test -f $$OUT_PWD/dragonEndPOS.sqlite3 || cp $$PWD/dragonEndPOS.sqlite3 $$OUT_PWD/

QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb
