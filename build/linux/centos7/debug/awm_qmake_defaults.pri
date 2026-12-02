include($$PWD/../../common/awm_qmake_debug.pri)

release {
    error("build/linux/centos7/debug is debug-only. Do not pass CONFIG+=release.")
}
