# QXlsx consumer settings (import). Include after AWM_REPO_ROOT / AWM_LIB_DIR are set.
# Does not add QXlsx SOURCES — link libQXlsx.so only.
# Added: 02.09.2026

include($$PWD/QXlsxVersion.pri)

INCLUDEPATH += $$QXlsxHeaderRoot
DEFINES += QXlsx_SHAREDLIB
LIBS += -L$$AWM_LIB_DIR -lQXlsx
