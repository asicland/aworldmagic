TEMPLATE = lib
CONFIG += shared
CONFIG += create_prl
CONFIG += link_prl
CONFIG += precompile_header

TARGET = AL_MainWindow

QT += core gui widgets qml quick quickwidgets help

# Bootstrap when qmake runs this .pro directly (subdirs make)
AWM_MODE_ROOT = $$clean_path($$PWD/..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

include($$PWD/../../../common/AL_MainWindow.pri)
