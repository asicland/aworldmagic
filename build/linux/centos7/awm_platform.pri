# Platform define for centos7
DEFINES += LINUX_PLATFORM_CENTOS7

# Vendored Tcl 8.6 (same tree as CentOS7 install/update package layout).
# Override: qmake AWM_TCL_PREFIX=/other/bin/local ...
# Must set AWM_TCL_LIB before common/awm_common_base.pri (isEmpty(AWM_TCL_LIB)).
isEmpty(AWM_TCL_PREFIX) {
    AWM_TCL_PREFIX = /soc_home/soc_data2/AWorldMagic/bin/local
}
!exists($$AWM_TCL_PREFIX/include/tcl.h)|!exists($$AWM_TCL_PREFIX/lib64/libtcl8.6.so) {
    error("CentOS7 Tcl 8.6 missing under $$AWM_TCL_PREFIX (need include/tcl.h and lib64/libtcl8.6.so)")
}
INCLUDEPATH += $$AWM_TCL_PREFIX/include
LIBS += -L$$AWM_TCL_PREFIX/lib64
QMAKE_RPATHDIR += $$AWM_TCL_PREFIX/lib64
AWM_TCL_LIB = -ltcl8.6
