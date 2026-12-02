TEMPLATE = lib
CONFIG += shared
CONFIG += precompile_header

TARGET = UI_View

QT += core gui qml quick quickwidgets

# Bootstrap when qmake runs this .pro directly (subdirs make)
AWM_MODE_ROOT = $$clean_path($$PWD/..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

include($$PWD/../../../common/UI_View.pri)
