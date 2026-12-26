include(../common.pri)

TARGET = tst_base

SOURCES += \
    tst_base.cpp \
    $$ROOT_DIR/src/base/Point.cpp \
    $$ROOT_DIR/src/base/Straight.cpp

HEADERS += \
    $$ROOT_DIR/src/base/Point.h \
    $$ROOT_DIR/src/base/Straight.h
