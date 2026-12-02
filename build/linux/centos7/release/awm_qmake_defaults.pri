include($$PWD/../../common/awm_qmake_release.pri)

debug {
    error("build/linux/centos7/release is release-only. Do not pass CONFIG+=debug.")
}
