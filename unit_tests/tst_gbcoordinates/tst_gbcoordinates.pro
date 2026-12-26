include(../common.pri)

TARGET = tst_gbcoordinates

RESOURCES += $$ROOT_DIR/res.qrc

FORMS += \
    $$ROOT_DIR/dialogs/widgets/gbcoordinates.ui \
    $$ROOT_DIR/dialogs/pointdialog.ui \
    $$ROOT_DIR/dialogs/beamdialog.ui \
    $$ROOT_DIR/dialogs/circledialog.ui \
    $$ROOT_DIR/dialogs/configdialog.ui \
    $$ROOT_DIR/dialogs/aboutdialog.ui

SOURCES += \
    tst_gbcoordinates.cpp \
    $$ROOT_DIR/src/base/Point.cpp \
    $$ROOT_DIR/src/base/Straight.cpp \
    $$ROOT_DIR/src/Geo/Coordinate.cpp \
    $$ROOT_DIR/src/Geo/Beam.cpp \
    $$ROOT_DIR/utils/config.cpp \
    $$ROOT_DIR/utils/qtpointitem.cpp \
    $$ROOT_DIR/utils/qtbeamitem.cpp \
    $$ROOT_DIR/utils/qtcircleitem.cpp \
    $$ROOT_DIR/dialogs/widgets/gbcoordinates.cpp \
    $$ROOT_DIR/dialogs/pointdialog.cpp \
    $$ROOT_DIR/dialogs/beamdialog.cpp \
    $$ROOT_DIR/dialogs/circledialog.cpp \
    $$ROOT_DIR/dialogs/configdialog.cpp \
    $$ROOT_DIR/dialogs/aboutdialog.cpp

HEADERS += \
    $$ROOT_DIR/src/base/Point.h \
    $$ROOT_DIR/src/base/Straight.h \
    $$ROOT_DIR/src/Geo/Coordinate.h \
    $$ROOT_DIR/src/Geo/Beam.h \
    $$ROOT_DIR/utils/config.h \
    $$ROOT_DIR/utils/qtpointitem.h \
    $$ROOT_DIR/utils/qtbeamitem.h \
    $$ROOT_DIR/utils/qtcircleitem.h \
    $$ROOT_DIR/dialogs/widgets/gbcoordinates.h \
    $$ROOT_DIR/dialogs/pointdialog.h \
    $$ROOT_DIR/dialogs/beamdialog.h \
    $$ROOT_DIR/dialogs/circledialog.h \
    $$ROOT_DIR/dialogs/configdialog.h \
    $$ROOT_DIR/dialogs/aboutdialog.h
