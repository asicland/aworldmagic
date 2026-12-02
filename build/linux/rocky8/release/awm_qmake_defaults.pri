include($$PWD/../../common/awm_qmake_release.pri)

debug {
    error("build/linux/rocky8/release is release-only. Do not pass CONFIG+=debug.")
}
