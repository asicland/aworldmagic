# Rocky8/Linux debug qmake defaults (included from mode awm_qmake_defaults.pri)

CONFIG -= release
CONFIG += debug

DEFINES += _DEBUG

QMAKE_CFLAGS += -g
QMAKE_CXXFLAGS += -g
