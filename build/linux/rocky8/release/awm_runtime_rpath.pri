# rocky8 release — embed RUNPATH for gcc / third-party libs (method 1).
# AWM_LIB_DIR and AWM_QT_PREFIX/lib are set in awm_common_base.pri.

isEmpty(AWM_GCC_ROOT) {
    AWM_GCC_DEFAULT = /home/awmroot/bin/local/gcc-11
    exists($$AWM_GCC_DEFAULT) {
        AWM_GCC_ROOT = $$AWM_GCC_DEFAULT
    }
}

isEmpty(AWM_THIRD_ROOT) {
    AWM_THIRD_DEFAULT = /home/awmroot/bin/local
    exists($$AWM_THIRD_DEFAULT/lib) {
        AWM_THIRD_ROOT = $$AWM_THIRD_DEFAULT
    }
}

!isEmpty(AWM_GCC_ROOT) {
    exists($$AWM_GCC_ROOT/lib64): QMAKE_RPATHDIR += $$AWM_GCC_ROOT/lib64
    exists($$AWM_GCC_ROOT/lib): QMAKE_RPATHDIR += $$AWM_GCC_ROOT/lib
}
!isEmpty(AWM_THIRD_ROOT) {
    exists($$AWM_THIRD_ROOT/lib64): QMAKE_RPATHDIR += $$AWM_THIRD_ROOT/lib64
    exists($$AWM_THIRD_ROOT/lib): QMAKE_RPATHDIR += $$AWM_THIRD_ROOT/lib
}
