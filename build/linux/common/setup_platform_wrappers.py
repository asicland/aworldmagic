#!/usr/bin/env python3
"""Generate mode wrappers and stub .pro under build/linux/<platform>/{debug,release}."""
from __future__ import annotations

import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
LINUX_DIR = SCRIPT_DIR.parent

sys.path.insert(0, str(SCRIPT_DIR))
import sync_pro_from_vcxproj as sync_cfg  # noqa: E402

PLATFORMS = {
    "centos7": "LINUX_PLATFORM_CENTOS7",
    "rocky8": "LINUX_PLATFORM_ROCKY8",
    "ubuntu22": "LINUX_PLATFORM_UBUNTU22",
}

QMAKE_WRAPPER = """#!/usr/bin/env bash
set -euo pipefail
exec "$(cd "$(dirname "$0")" && pwd)/../../common/qmake" "$@"
"""

SYNC_WRAPPER = """#!/usr/bin/env python3
import subprocess
import sys
from pathlib import Path

common = Path(__file__).resolve().parent.parent.parent / "common" / "sync_pro_from_vcxproj.py"
sys.exit(subprocess.call([sys.executable, str(common)]))
"""

BUILD_CONFIG_PLATFORM = """#!/bin/csh
# Platform build environment — sources common defaults
source {common_rel}/build_config.default.sh
"""


MODE_ROOT_BOOTSTRAP = """# Bootstrap when qmake runs this .pro directly (subdirs make)
AWM_MODE_ROOT = $$clean_path($$PWD/..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

"""

ARTIFACT_DIRS_LIB = """DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

"""

ARTIFACT_DIRS_APP = """DESTDIR = $$PWD
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

"""


def write_ui_editor_ex2_stub(mode_dir: Path) -> None:
    """Static lib stub: isolated moc/obj so leftover UI/moc AL_UI files cannot mix."""
    sub_dir = mode_dir / "UI_EditorEx2"
    sub_dir.mkdir(parents=True, exist_ok=True)
    body = """TEMPLATE = lib
CONFIG += staticlib
CONFIG += precompile_header
CONFIG += object_parallel_to_source

TARGET = UI_EditorEx2

QT += core gui widgets xml printsupport quickwidgets svg help qml quick concurrent

# Bootstrap when qmake runs this .pro directly (subdirs make)
AWM_MODE_ROOT = $$clean_path($$PWD/..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

DESTDIR = $$AWM_LIB_DIR
OBJECTS_DIR = $$PWD/obj
MOC_DIR = $$PWD/moc
RCC_DIR = $$PWD/rcc
UI_DIR = $$PWD/ui

include($$PWD/../../../common/UI_EditorEx2.pri)
"""
    (sub_dir / "UI_EditorEx2.pro").write_text(body, encoding="utf-8", newline="\n")


def write_library_stub(mode_dir: Path, target: str, cfg: dict) -> None:
    sub_dir = mode_dir / target
    sub_dir.mkdir(parents=True, exist_ok=True)

    config_lines = ["CONFIG += shared"]
    if cfg.get("plugin"):
        config_lines.append("CONFIG += plugin")
    for c in cfg.get("config_extra", []):
        config_lines.append(f"CONFIG += {c}")

    qt_line = "QT += " + " ".join(cfg["qt"])
    config_block = "\n".join(config_lines)

    body = f"""TEMPLATE = lib
{config_block}

TARGET = {target}

{qt_line}

{MODE_ROOT_BOOTSTRAP}{ARTIFACT_DIRS_LIB}include($$PWD/../../../common/{target}.pri)
"""
    (sub_dir / f"{target}.pro").write_text(body, encoding="utf-8")


def write_app_stub(mode_dir: Path) -> None:
    target = sync_cfg.APP_TARGET["name"]
    sub_dir = mode_dir / target
    sub_dir.mkdir(parents=True, exist_ok=True)

    qt_line = "QT += " + " ".join(sync_cfg.APP_TARGET["qt"])

    body = f"""TEMPLATE = app

TARGET = {target}

{qt_line}

CONFIG += lrelease
CONFIG += embed_translations
CONFIG += precompile_header

{MODE_ROOT_BOOTSTRAP}{ARTIFACT_DIRS_APP}include($$PWD/../../../common/{target}.pri)
"""
    (sub_dir / f"{target}.pro").write_text(body, encoding="utf-8")


QXLSX_STUB_BOOTSTRAP = """# Bootstrap when qmake runs this .pro directly (subdirs make)
# PWD is <mode>/OpenSource/QXlsx — mode root is two levels up.
AWM_MODE_ROOT = $$clean_path($$PWD/../..)
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$AWM_MODE_ROOT/awm_common.pri)

"""


def write_qxlsx_stub(mode_dir: Path) -> None:
    sub_dir = mode_dir / "OpenSource" / "QXlsx"
    sub_dir.mkdir(parents=True, exist_ok=True)
    body = f"""TEMPLATE = lib
CONFIG += shared

TARGET = QXlsx

QT += core gui

{QXLSX_STUB_BOOTSTRAP}{ARTIFACT_DIRS_LIB}include($$PWD/../../../../common/OpenSource/QXlsx/QXlsx.pri)
"""
    (sub_dir / "QXlsx.pro").write_text(body, encoding="utf-8")


def write_mode_stubs(mode_dir: Path) -> None:
    for target, cfg in sync_cfg.LIBRARY_TARGETS.items():
        write_library_stub(mode_dir, target, cfg)
    write_ui_editor_ex2_stub(mode_dir)
    write_qxlsx_stub(mode_dir)
    write_app_stub(mode_dir)


def write_mode(platform: str, mode: str, define: str) -> None:
    mode_dir = LINUX_DIR / platform / mode
    mode_dir.mkdir(parents=True, exist_ok=True)
    rel_path = f"build/linux/{platform}/{mode}"

    (mode_dir / "AWorldMagic.pro").write_text(
        f"""AWM_MODE_ROOT = $$PWD
AWM_LIB_DIR = $$clean_path($$AWM_MODE_ROOT/lib)

include($$PWD/awm_qmake_defaults.pri)
include($$PWD/../../common/AWorldMagic.subdirs.pri)
""",
        encoding="utf-8",
    )

    rpath_include = ""
    if platform == "rocky8" and mode == "release":
        rpath_include = "include($$PWD/awm_runtime_rpath.pri)\n"

    (mode_dir / "awm_common.pri").write_text(
        f"""include($$PWD/awm_qmake_defaults.pri)
include($$PWD/../awm_platform.pri)
include($$PWD/../../common/awm_common_base.pri)
{rpath_include}""",
        encoding="utf-8",
    )

    if mode == "debug":
        defaults = f"""include($$PWD/../../common/awm_qmake_debug.pri)

release {{
    error("{rel_path} is debug-only. Do not pass CONFIG+=release.")
}}
"""
    else:
        defaults = f"""include($$PWD/../../common/awm_qmake_release.pri)

debug {{
    error("{rel_path} is release-only. Do not pass CONFIG+=debug.")
}}
"""

    (mode_dir / "awm_qmake_defaults.pri").write_text(defaults, encoding="utf-8")
    (mode_dir / "qmake").write_text(QMAKE_WRAPPER, encoding="utf-8", newline="\n")
    (mode_dir / "sync_pro_from_vcxproj.py").write_text(SYNC_WRAPPER, encoding="utf-8")

    write_mode_stubs(mode_dir)

    build_md = f"""# {platform} {mode} — qmake build

## Sync module .pri from vcxproj (updates common/)

```bash
cd build/linux/common
py -3 sync_pro_from_vcxproj.py
py -3 setup_platform_wrappers.py
```

## Build

```bash
source build/linux/{platform}/build_config.sh
cd build/linux/{platform}/{mode}
chmod +x qmake
./qmake AWorldMagic.pro
make -j$(nproc)
```

## Output

- Libraries: `build/linux/{platform}/{mode}/lib/*.so`
- Executable: `build/linux/{platform}/{mode}/BaseLayOut/BaseLayOut`
- Intermediate: `build/linux/{platform}/{mode}/<TARGET>/obj/`

Shared sources: [`build/linux/common/*.pri`](../../common/).  
Stub entry: `<TARGET>/<TARGET>.pro` in this directory.
"""
    if platform == "rocky8" and mode == "release":
        build_md += """
## Runtime / RPATH verification

rocky8 release embeds RUNPATH via [`awm_runtime_rpath.pri`](awm_runtime_rpath.pri) when gcc/third-party dirs exist, plus paths from [`awm_common_base.pri`](../../common/awm_common_base.pri) (mode `lib/`, Qt prefix). Rebuild after changing RPATH settings:

```bash
source build/linux/rocky8/build_config.sh
cd build/linux/rocky8/release
./qmake AWorldMagic.pro
make -j$(nproc)
```

Check embedded paths:

```bash
readelf -d BaseLayOut/BaseLayOut | grep -E 'RPATH|RUNPATH'
readelf -d lib/libKactusAPI.so | grep -E 'RPATH|RUNPATH'
```
"""
    (mode_dir / "BUILD.md").write_text(build_md, encoding="utf-8")


def main() -> None:
    for platform, define in PLATFORMS.items():
        plat_dir = LINUX_DIR / platform
        plat_dir.mkdir(parents=True, exist_ok=True)

        platform_pri = f"# Platform define for {platform}\nDEFINES += {define}\n"
        # CentOS7: vendored Tcl 8.6 under AWorldMagic bin/local (no system Tcl / no rewrite).
        if platform == "centos7":
            platform_pri += (
                "\n"
                "# Vendored Tcl 8.6 (same tree as CentOS7 install/update package layout).\n"
                "# Override: qmake AWM_TCL_PREFIX=/other/bin/local ...\n"
                "# Must set AWM_TCL_LIB before common/awm_common_base.pri (isEmpty(AWM_TCL_LIB)).\n"
                "isEmpty(AWM_TCL_PREFIX) {\n"
                "    AWM_TCL_PREFIX = /soc_home/soc_data2/AWorldMagic/bin/local\n"
                "}\n"
                "!exists($$AWM_TCL_PREFIX/include/tcl.h)|!exists($$AWM_TCL_PREFIX/lib64/libtcl8.6.so) {\n"
                "    error(\"CentOS7 Tcl 8.6 missing under $$AWM_TCL_PREFIX (need include/tcl.h and lib64/libtcl8.6.so)\")\n"
                "}\n"
                "INCLUDEPATH += $$AWM_TCL_PREFIX/include\n"
                "LIBS += -L$$AWM_TCL_PREFIX/lib64\n"
                "QMAKE_RPATHDIR += $$AWM_TCL_PREFIX/lib64\n"
                "AWM_TCL_LIB = -ltcl8.6\n"
            )
        (plat_dir / "awm_platform.pri").write_text(platform_pri, encoding="utf-8")

        (plat_dir / "build_config.sh").write_text(
            BUILD_CONFIG_PLATFORM.format(common_rel="../common"),
            encoding="utf-8",
        )

        for mode in ("debug", "release"):
            write_mode(platform, mode, define)
            print(f"Wrote {platform}/{mode} (+ {len(sync_cfg.LIBRARY_TARGETS) + 2} stub .pro)")

    readme = LINUX_DIR / "README.md"
    readme.write_text(
        r"""# build/linux — qmake shared-library build

## Layout

| Path | Role |
|------|------|
| [`common/*.pri`](common/) | Shared SOURCES/HEADERS (sync from vcxproj) |
| [`common/ThirdParty/`](common/ThirdParty/) | QXlsx version SSOT + compile/consumer (Pattern A) |
| [`common/OpenSource/QXlsx/`](common/OpenSource/QXlsx/) | QXlsx shared library pri → `libQXlsx.so` |
| [`common/AWorldMagic.subdirs.pri`](common/AWorldMagic.subdirs.pri) | SUBDIRS + build order |
| `<platform>/debug\|release/<TARGET>/<TARGET>.pro` | Stub entry (TEMPLATE, TARGET, artifact dirs) |
| `<platform>/debug\|release/` | Build root — run `./qmake AWorldMagic.pro` here |

Platforms: `centos7`, `rocky8`, `ubuntu22`.

## Regenerate after vcxproj changes

```bash
cd build/linux/common
py -3 sync_pro_from_vcxproj.py
py -3 setup_platform_wrappers.py
```

## Build example (rocky8 debug)

```bash
source build/linux/rocky8/build_config.sh
cd build/linux/rocky8/debug
./qmake AWorldMagic.pro
make -j$(nproc)
```

Qt: default `/home/awmroot/bin/local/QT/6.9.3/release` when present; otherwise the `qmake` on PATH (`AWM_QT_PREFIX` to override).
Tcl: auto-detect `libtcl8.6` / `libtcl8.5` under `/usr/lib64` or `/usr/lib` (`AWM_TCL_LIB` to override).
centos7 uses vendored Tcl 8.6 under `/soc_home/soc_data2/AWorldMagic/bin/local` (`include/tcl.h`, `lib64/libtcl8.6.so`; override with `AWM_TCL_PREFIX`).

Artifacts: `lib/*.so`, `BaseLayOut/BaseLayOut`, `<TARGET>/obj/` under the mode folder.

## Install package (centos7 / rocky8)

After `make`, run from the platform `debug` or `release` build root:

```bash
chmod +x install.sh
./install.sh --ver=1.0.2.3
./install.sh --get_cur_ver
source ./install.sh --ver=1.0.2.3
./install.sh --help
```

- Shared logic: [`common/install_package.sh`](common/install_package.sh)
- Each wrapper sets its own `AWM_INSTALL_PATH` (Debug/Release, centos7 vs rocky8).
- Creates `appc_<version>.tgz` ( `BaseLayOut/BaseLayOut` + `lib/` ) and writes `awm_package_version.txt` under the install path.
""",
        encoding="utf-8",
    )
    print(f"Wrote {readme}")


if __name__ == "__main__":
    main()
