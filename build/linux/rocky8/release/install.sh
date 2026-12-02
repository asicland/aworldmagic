#!/bin/sh
AWM_INSTALL_PATH="/home/awmroot/soc_home/soc_data2/AWorldMagic/UpdatePackage/Release/gui/appc"
export AWM_INSTALL_PATH

AWM_INSTALL_SOURCED=0
if [ -n "${BASH_VERSION:-}" ]; then
    if [ "${BASH_SOURCE[0]}" != "$0" ]; then
        AWM_INSTALL_SOURCED=1
    fi
else
    case $0 in
        sh|dash|bash|ksh|*/sh|*-sh)
            AWM_INSTALL_SOURCED=1
            ;;
    esac
fi
export AWM_INSTALL_SOURCED

if [ -n "${BASH_VERSION:-}" ]; then
    _awm_wrapper=${BASH_SOURCE[0]}
else
    _awm_wrapper=$0
fi

case ${_awm_wrapper} in
    sh|dash|bash|ksh|*/sh|*-sh)
        _awm_wrapper=./install.sh
        ;;
esac

_awm_script_dir=$(CDPATH= cd -- "$(dirname "${_awm_wrapper}")" && pwd)
. "${_awm_script_dir}/../../common/install_package.sh"

if ! awm_install_main "$@"; then
    if [ "${AWM_INSTALL_SOURCED}" -eq 1 ]; then
        return 1
    fi
    exit 1
fi
