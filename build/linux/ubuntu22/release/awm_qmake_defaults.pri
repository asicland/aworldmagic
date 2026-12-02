include($$PWD/../../common/awm_qmake_release.pri)

debug {
    error("build/linux/ubuntu22/release is release-only. Do not pass CONFIG+=debug.")
}
