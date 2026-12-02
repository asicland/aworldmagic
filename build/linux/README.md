# build/linux — qmake shared-library build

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
