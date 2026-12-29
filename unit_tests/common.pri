# Configuração compartilhada para os testes unitários do QtKamal (QTest)
# NENHUM arquivo fora de unit_tests/ deve ser alterado.

QT += core gui widgets network xml testlib
CONFIG += c++11 testcase

ROOT_DIR = $$clean_path($$PWD/..)

INCLUDEPATH += \
    $$ROOT_DIR \
    $$ROOT_DIR/src/base \
    $$ROOT_DIR/src/Geo \
    $$ROOT_DIR/src/Calc \
    $$ROOT_DIR/utils \
    $$ROOT_DIR/dialogs \
    $$ROOT_DIR/dialogs/widgets

DEPENDPATH += $$INCLUDEPATH

DEFINES += QT_DEPRECATED_WARNINGS QT_NO_DEBUG_OUTPUT QT_NO_WARNING_OUTPUT
DEFINES += QTKAMAL_TESTDATA_DIR=\\\"$$PWD/testdata\\\"

# Suporte a GSL (exigido por LinearSolver)
unix|win32: LIBS += -lgsl -lgslcblas

# Suporte opcional a QuaZip / KMZ (detectado automaticamente)
exists(/usr/include/quazip/JlCompress.h) | exists(/usr/include/quazip5/JlCompress.h) {
    LIBS += -lquazip5
    DEFINES += QUAZIP
}

# Cobertura de código opcional: passe CONFIG+=coverage ao qmake
coverage {
    QMAKE_CXXFLAGS += --coverage -O0 -g
    QMAKE_LFLAGS += --coverage
}

# Evita poluir a árvore com arquivos intermediários dentro de cada pasta de teste
MOC_DIR = $$OUT_PWD/.moc
UI_DIR = $$OUT_PWD/.ui
RCC_DIR = $$OUT_PWD/.rcc
OBJECTS_DIR = $$OUT_PWD/.obj
