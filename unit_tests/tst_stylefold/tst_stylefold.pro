include(../common.pri)

TARGET = tst_stylefold

RESOURCES += $$ROOT_DIR/res.qrc

SOURCES += \
    tst_stylefold.cpp \
    $$ROOT_DIR/utils/stylefold.cpp \
    $$ROOT_DIR/utils/networkicon.cpp

HEADERS += \
    $$ROOT_DIR/utils/stylefold.h \
    $$ROOT_DIR/utils/networkicon.h
