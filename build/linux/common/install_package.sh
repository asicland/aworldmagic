#!/bin/sh
# Shared AWorldMagic GUI package install logic for Linux build roots.
# Platform wrappers set AWM_INSTALL_PATH and source this file.
# Do not use set -e/-u here: sourcing would enable them in the parent shell.

AWM_INSTALL_VERSION=""
AWM_INSTALL_GET_CUR_VER=0
AWM_INSTALL_ACTION="install"

awm_install_finish() {
    _code=${1:-0}
    if [ "${AWM_INSTALL_SOURCED:-0}" -eq 1 ]; then
        return "${_code}"
    fi
    exit "${_code}"
}

awm_install_print_usage() {
    cat <<'EOF'
Usage: ./install.sh --ver=X.X.X.X
       ./install.sh --get_cur_ver

Package the local build artifacts and deploy them to the configured install path.

Options:
  --ver=X.X.X.X   Package version (required for install, four numeric segments;
                  must be newer than awm_package_version.txt in install path)
  --get_cur_ver   Print version from install path awm_package_version.txt
  --help          Show this help message

Run from the platform build root (debug or release) after make:
  - BaseLayOut/BaseLayOut
  - lib/*.so

Run examples:
  ./install.sh --ver=1.0.2.3
  ./install.sh --get_cur_ver
  source ./install.sh --ver=1.0.2.3

The install path is defined by the platform wrapper script.
EOF
}

awm_install_print_error() {
    message="$1"
    echo "ERROR: ${message}" >&2
    echo "Guide: ./install.sh --help" >&2
}

awm_install_validate_version() {
    version="$1"

    case "${version}" in
        *[!0-9.]*|'') return 1 ;;
    esac

    dot_count=$(printf '%s' "${version}" | tr -cd '.' | wc -c | tr -d ' ')
    if [ "${dot_count}" -ne 3 ]; then
        return 1
    fi

    old_ifs=${IFS}
    IFS=.
    set -- ${version}
    IFS=${old_ifs}

    if [ $# -ne 4 ]; then
        return 1
    fi

    for segment; do
        case "${segment}" in
            ''|*[!0-9]*) return 1 ;;
        esac
    done

    return 0
}

awm_install_read_stored_version() {
    version_file="${AWM_INSTALL_PATH}/awm_package_version.txt"
    if [ ! -f "${version_file}" ]; then
        return 1
    fi

    stored_version=$(tr -d '\r\n' < "${version_file}")
    if [ -z "${stored_version}" ]; then
        return 1
    fi

    printf '%s' "${stored_version}"
    return 0
}

# Prints -1 if $1 < $2, 0 if equal, 1 if $1 > $2
awm_install_version_cmp() {
    left="$1"
    right="$2"
    old_ifs=${IFS}

    IFS=.
    set -- ${left}
    left1=$1
    left2=$2
    left3=$3
    left4=$4
    set -- ${right}
    right1=$1
    right2=$2
    right3=$3
    right4=$4
    IFS=${old_ifs}

    for index in 1 2 3 4; do
        eval "l=\$left${index}"
        eval "r=\$right${index}"
        if [ "$((10#${l}))" -lt "$((10#${r}))" ]; then
            printf '%s' "-1"
            return 0
        fi
        if [ "$((10#${l}))" -gt "$((10#${r}))" ]; then
            printf '%s' "1"
            return 0
        fi
    done

    printf '%s' "0"
    return 0
}

awm_install_validate_new_version() {
    if [ -z "${AWM_INSTALL_PATH:-}" ]; then
        awm_install_print_error "AWM_INSTALL_PATH is not configured"
        return 1
    fi

    if ! stored_version=$(awm_install_read_stored_version); then
        return 0
    fi

    if ! awm_install_validate_version "${stored_version}"; then
        awm_install_print_error "installed version file has invalid format: ${stored_version}"
        return 1
    fi

    cmp_result=$(awm_install_version_cmp "${AWM_INSTALL_VERSION}" "${stored_version}")
    if [ "${cmp_result}" -eq 0 ]; then
        awm_install_print_error "version ${AWM_INSTALL_VERSION} is the same as installed version ${stored_version}"
        return 1
    fi
    if [ "${cmp_result}" -lt 0 ]; then
        awm_install_print_error "version ${AWM_INSTALL_VERSION} is older than installed version ${stored_version}"
        return 1
    fi

    return 0
}

awm_install_parse_args() {
    AWM_INSTALL_ACTION=install
    AWM_INSTALL_GET_CUR_VER=0
    AWM_INSTALL_VERSION=""

    if [ $# -eq 0 ]; then
        awm_install_print_error "version is required (--ver=X.X.X.X) or use --get_cur_ver"
        return 1
    fi

    for arg; do
        case "${arg}" in
            --help)
                awm_install_print_usage
                AWM_INSTALL_ACTION=help
                return 0
                ;;
            --get_cur_ver)
                AWM_INSTALL_GET_CUR_VER=1
                ;;
            --ver=*)
                AWM_INSTALL_VERSION=${arg#--ver=}
                ;;
            *)
                awm_install_print_error "unknown argument: ${arg}"
                return 1
                ;;
        esac
    done

    if [ "${AWM_INSTALL_GET_CUR_VER}" -eq 1 ]; then
        if [ -n "${AWM_INSTALL_VERSION}" ]; then
            awm_install_print_error "--get_cur_ver cannot be used with --ver"
            return 1
        fi
        AWM_INSTALL_ACTION=get_cur_ver
        return 0
    fi

    if [ -z "${AWM_INSTALL_VERSION}" ]; then
        awm_install_print_error "version is required (--ver=X.X.X.X)"
        return 1
    fi

    if ! awm_install_validate_version "${AWM_INSTALL_VERSION}"; then
        awm_install_print_error "invalid version format: ${AWM_INSTALL_VERSION} (expected X.X.X.X)"
        return 1
    fi

    return 0
}

awm_install_has_shared_libraries() {
    for library in ./lib/*.so; do
        if [ -f "${library}" ]; then
            return 0
        fi
    done

    return 1
}

awm_install_count_shared_libraries() {
    count=0
    for library in ./lib/*.so; do
        if [ -f "${library}" ]; then
            count=$((count + 1))
        fi
    done

    printf '%s' "${count}"
}

awm_install_human_size() {
    target_path="$1"
    if [ ! -f "${target_path}" ]; then
        printf '%s' "n/a"
        return 0
    fi

    if command -v du > /dev/null 2>&1; then
        du -h "${target_path}" | awk '{print $1}'
        return 0
    fi

    ls -lh "${target_path}" | awk '{print $5}'
}

awm_install_print_result_summary() {
    package_name="$1"
    installed_package="$2"
    previous_version="$3"
    build_root="$4"
    lib_count="$5"
    install_time="$6"

    echo "========================================"
    echo "AWorldMagic package install completed"
    echo "========================================"
    echo "Status              : SUCCESS"
    echo "Install time        : ${install_time}"
    echo "Build root          : ${build_root}"
    echo "Install path        : ${AWM_INSTALL_PATH}"
    echo ""
    echo "[Version]"
    echo "  Installed version : ${AWM_INSTALL_VERSION}"
    echo "  Previous version  : ${previous_version}"
    echo "  Version file      : ${AWM_INSTALL_PATH}/awm_package_version.txt"
    echo ""
    echo "[Package archive]"
    echo "  Archive name      : ${package_name}"
    echo "  Archive path      : ${installed_package}"
    echo "  Archive size      : $(awm_install_human_size "${installed_package}")"
    echo "  Archive format    : tar.gz (.tgz)"
    echo ""
    echo "[Packaged source artifacts]"
    echo "  Executable        : BaseLayOut/BaseLayOut"
    if [ -f "./BaseLayOut/BaseLayOut" ]; then
        echo "  Executable size   : $(awm_install_human_size "./BaseLayOut/BaseLayOut")"
        echo "  Executable mode   : $(ls -l "./BaseLayOut/BaseLayOut" | awk '{print $1}')"
    fi
    echo "  Shared libraries  : ${lib_count} file(s) under lib/"
    for library in ./lib/*.so; do
        if [ -f "${library}" ]; then
            echo "    - ${library} ($(awm_install_human_size "${library}"), $(ls -l "${library}" | awk '{print $1}'))"
        fi
    done
    echo ""
    echo "[Archive member list]"
    archive_list=$(tar tzf "${installed_package}" 2>/dev/null)
    if [ -n "${archive_list}" ]; then
        printf '%s\n' "${archive_list}" | sed 's/^/    /'
    else
        echo "    (unable to list archive members)"
    fi
    echo "========================================"
}

awm_install_validate_inputs() {
    if [ -z "${AWM_INSTALL_PATH:-}" ]; then
        awm_install_print_error "AWM_INSTALL_PATH is not configured"
        return 1
    fi

    if [ ! -f "./BaseLayOut/BaseLayOut" ]; then
        awm_install_print_error "missing build artifact: ./BaseLayOut/BaseLayOut"
        return 1
    fi

    if [ ! -d "./lib" ]; then
        awm_install_print_error "missing build artifact directory: ./lib"
        return 1
    fi

    if ! awm_install_has_shared_libraries; then
        awm_install_print_error "no shared libraries found in ./lib"
        return 1
    fi

    if ! command -v tar > /dev/null 2>&1; then
        awm_install_print_error "tar command is not available"
        return 1
    fi

    return 0
}

awm_install_run() {
    package_name="appc_${AWM_INSTALL_VERSION}.tgz"
    installed_package="${AWM_INSTALL_PATH}/${package_name}"
    build_root=$(pwd)
    install_time=$(date '+%Y-%m-%d %H:%M:%S %Z' 2>/dev/null || date)
    previous_version="(none)"
    lib_count=$(awm_install_count_shared_libraries)

    if previous=$(awm_install_read_stored_version); then
        previous_version="${previous}"
    fi

    tar czf "${package_name}" BaseLayOut/BaseLayOut lib/

    mkdir -p "${AWM_INSTALL_PATH}"
    mv -f "${package_name}" "${AWM_INSTALL_PATH}/"

    printf '%s\n' "${AWM_INSTALL_VERSION}" > "${AWM_INSTALL_PATH}/awm_package_version.txt"

    awm_install_print_result_summary \
        "${package_name}" \
        "${installed_package}" \
        "${previous_version}" \
        "${build_root}" \
        "${lib_count}" \
        "${install_time}"
}

awm_install_get_cur_ver() {
    if [ -z "${AWM_INSTALL_PATH:-}" ]; then
        awm_install_print_error "AWM_INSTALL_PATH is not configured"
        return 1
    fi

    if ! current_version=$(awm_install_read_stored_version); then
        awm_install_print_error "version file not found or empty: ${AWM_INSTALL_PATH}/awm_package_version.txt"
        return 1
    fi

    printf '%s\n' "${current_version}"
    return 0
}

awm_install_main() {
    if ! awm_install_parse_args "$@"; then
        return 1
    fi

    if [ "${AWM_INSTALL_ACTION}" = "help" ]; then
        return 0
    fi

    if [ "${AWM_INSTALL_ACTION}" = "get_cur_ver" ]; then
        awm_install_get_cur_ver
        return $?
    fi

    if ! awm_install_validate_inputs; then
        return 1
    fi

    if ! awm_install_validate_new_version; then
        return 1
    fi

    awm_install_run
    return $?
}

case "$0" in
    */install_package.sh|install_package.sh)
        AWM_INSTALL_SOURCED=0
        export AWM_INSTALL_SOURCED
        if ! awm_install_main "$@"; then
            awm_install_finish 1
        fi
        ;;
esac
