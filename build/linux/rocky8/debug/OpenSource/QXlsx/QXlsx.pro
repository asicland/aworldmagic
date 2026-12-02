TEMPLATE = lib
CONFIG += shared

TARGET = QXlsx

QT += core gui

# Bootstrap when qmake runs this .pro directly (subdirs make)
# PWD is <mode>/OpenSource/QXlsx — mode root is two levels up.
AWM_MODE_ROOT = $$clean_path($$PWD/../..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

include($$PWD/../../../../common/OpenSource/QXlsx/QXlsx.pri)
