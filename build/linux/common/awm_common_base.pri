# Shared qmake settings for all Linux platforms (included from mode awm_common.pri)
# Requires AWM_MODE_ROOT (and optionally AWM_LIB_DIR) from mode AWorldMagic.pro

isEmpty(AWM_MODE_ROOT) {
    error("AWM_MODE_ROOT must be set before including awm_common_base.pri")
}

isEmpty(AWM_LIB_DIR) {
    AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)
}

isEmpty(AWM_REPO_ROOT) {
    AWM_REPO_ROOT = $$clean_path($$AWM_MODE_ROOT/../../../../)
}

isEmpty(AWM_QT_PREFIX) {
    AWM_QT_DEFAULT = /home/awmroot/bin/local/QT/6.9.3/release
    exists($$AWM_QT_DEFAULT/lib) {
        AWM_QT_PREFIX = $$AWM_QT_DEFAULT
    } else {
        # Host qmake's own Qt (ubuntu22 / machines without awmroot layout)
        AWM_QT_PREFIX = $$[QT_INSTALL_PREFIX]
    }
}

INCLUDEPATH += \
    $$AWM_REPO_ROOT/inc \
    $$AWM_REPO_ROOT/src_qt \
    $$AWM_REPO_ROOT/src_mvvm

QMAKE_CXXFLAGS += -std=c++20
# PCH is compiled as a main file (-x c++-header); GCC warns on #pragma once there.
QMAKE_CXXFLAGS += -Wno-pragma-once-outside-header

DEFINES += ASICLAND_QT_APP

# PCH (inc/AwmQT/BuildOptions_Include.h) includes QtConcurrent; AL_Model / UI / AL_ViewModel call QtConcurrent::run.
QT += concurrent

QT_INSTALL_PREFIX = $$AWM_QT_PREFIX

exists($$AWM_QT_PREFIX/lib) {
    LIBS += -L$$AWM_QT_PREFIX/lib
    QMAKE_RPATHDIR += $$AWM_QT_PREFIX/lib
}

# Tcl — prefer installed soname; override with AWM_TCL_LIB=-ltcl8.6 (or -ltcl)
isEmpty(AWM_TCL_LIB) {
    exists(/usr/lib64/libtcl8.6.so)|exists(/usr/lib/libtcl8.6.so) {
        AWM_TCL_LIB = -ltcl8.6
    } else:exists(/usr/lib64/libtcl8.5.so)|exists(/usr/lib/libtcl8.5.so) {
        AWM_TCL_LIB = -ltcl8.5
    } else {
        AWM_TCL_LIB = -ltcl8.6
    }
}
LIBS += $$AWM_TCL_LIB

QMAKE_LFLAGS += -Wl,-rpath,$$AWM_LIB_DIR
