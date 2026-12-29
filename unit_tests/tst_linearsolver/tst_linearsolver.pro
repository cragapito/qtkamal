include(../common.pri)

TARGET = tst_linearsolver

SOURCES += \
    tst_linearsolver.cpp \
    $$ROOT_DIR/src/base/Point.cpp \
    $$ROOT_DIR/src/base/Straight.cpp \
    $$ROOT_DIR/src/Geo/Coordinate.cpp \
    $$ROOT_DIR/src/Geo/Beam.cpp \
    $$ROOT_DIR/src/Calc/LinearSolver.cpp

HEADERS += \
    $$ROOT_DIR/src/base/Point.h \
    $$ROOT_DIR/src/base/Straight.h \
    $$ROOT_DIR/src/Geo/Coordinate.h \
    $$ROOT_DIR/src/Geo/Beam.h \
    $$ROOT_DIR/src/Calc/LinearSolver.h
