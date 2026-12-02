AWM_MODE_ROOT = $$PWD
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$PWD/awm_qmake_defaults.pri)
include($$PWD/../../common/AWorldMagic.subdirs.pri)
