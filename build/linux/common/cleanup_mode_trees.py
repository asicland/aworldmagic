#!/usr/bin/env python3
"""Remove per-mode leaf .pro and obsolete duplicate scripts from platform/mode folders."""
from __future__ import annotations

import shutil
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
LINUX_DIR = SCRIPT_DIR.parent

PLATFORMS = ("centos7", "rocky8", "ubuntu22")
MODES = ("debug", "release")

SUBPROJECTS = (
    "AL_Comm",
    "IPXACTModels",
    "KactusAPI",
    "AWorldMagicAPI",
    "AL_Signal2",
    "UI_View",
    "UI",
    "AL_Interface",
    "AL_Behavior",
    "AL_Model",
    "AL_ViewModel",
    "AL_View",
    "AL_Factory",
    "AL_MainWindow",
    "BaseLayOut",
)

OBSOLETE_MODE_FILES = (
    "generate_libraries.py",
    "fix_backslashes.py",
    "fix_backslashes.sh",
    "fix_pro_files.py",
    "SETUP_STATUS.md",
    "SETUP_INSTRUCTIONS.md",
    "README_SHARED_LIBS.md",
    "build_config.sh",
)


def main() -> None:
    for platform in PLATFORMS:
        for mode in MODES:
            mode_dir = LINUX_DIR / platform / mode
            if not mode_dir.is_dir():
                continue

            for name in OBSOLETE_MODE_FILES:
                path = mode_dir / name
                if path.is_file():
                    path.unlink()
                    print(f"Removed {path.relative_to(LINUX_DIR)}")

            lib_dir = mode_dir / "lib"
            if lib_dir.is_dir():
                shutil.rmtree(lib_dir)
                print(f"Removed dir {lib_dir.relative_to(LINUX_DIR)}")

            for stale_file in (".qmake.stash", "Makefile"):
                path = mode_dir / stale_file
                if path.is_file():
                    path.unlink()
                    print(f"Removed {path.relative_to(LINUX_DIR)}")

            artifact_dirs = ("obj", "moc", "rcc", "ui")
            for sub in SUBPROJECTS:
                sub_dir = mode_dir / sub
                if not sub_dir.is_dir():
                    continue
                stub_pro = sub_dir / f"{sub}.pro"
                for artifact in artifact_dirs:
                    path = sub_dir / artifact
                    if path.is_dir():
                        shutil.rmtree(path)
                        print(f"Removed dir {path.relative_to(LINUX_DIR)}")
                for name in ("Makefile", ".qmake.stash"):
                    path = sub_dir / name
                    if path.is_file():
                        path.unlink()
                        print(f"Removed {path.relative_to(LINUX_DIR)}")
                for item in list(sub_dir.iterdir()):
                    if item == stub_pro:
                        continue
                    if item.is_dir():
                        shutil.rmtree(item)
                        print(f"Removed dir {item.relative_to(LINUX_DIR)}")
                    elif item.is_file():
                        item.unlink()
                        print(f"Removed {item.relative_to(LINUX_DIR)}")

    build_dir = LINUX_DIR.parent
    stale_roots = [
        build_dir / "rocky8",
        build_dir / "centos7",
    ]
    for stale in stale_roots:
        if stale.is_dir():
            shutil.rmtree(stale)
            print(f"Removed stale tree {stale}")

    print("Cleanup done.")


if __name__ == "__main__":
    main()
