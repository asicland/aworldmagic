TEMPLATE = lib
CONFIG += shared
CONFIG += plugin
CONFIG += precompile_header
CONFIG += object_parallel_to_source

TARGET = UI

QT += core gui widgets xml printsupport quickwidgets svg help qml quick

# Bootstrap when qmake runs this .pro directly (subdirs make)
AWM_MODE_ROOT = $$clean_path($$PWD/..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

include($$PWD/../../../common/UI.pri)
