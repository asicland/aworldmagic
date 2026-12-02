#!/usr/bin/env python3
"""
Fix .pri files in this directory: add missing backslashes in SOURCES/HEADERS/FORMS/RESOURCES.
Run from build/linux/common after sync_pro_from_vcxproj.py if needed.
"""
import os
import re


def fix_pro_file(filepath: str) -> None:
    with open(filepath, encoding="utf-8") as f:
        content = f.read()

    lines = content.split("\n")
    fixed_lines: list[str] = []
    in_section = False

    i = 0
    while i < len(lines):
        line = lines[i]
        stripped = line.rstrip()

        if re.match(r"^(SOURCES|HEADERS|FORMS|RESOURCES)\s*\+=\s*\\?$", stripped):
            in_section = True
            fixed_lines.append(stripped if stripped.endswith("\\") else stripped + " \\")
            i += 1
            continue

        if in_section:
            if stripped == "" or re.match(r"^[A-Z_][A-Z0-9_]*\s*[+=]", stripped):
                in_section = False
                fixed_lines.append(line)
                i += 1
                continue

            if stripped.strip() and not stripped.strip().startswith("#"):
                has_next = False
                for j in range(i + 1, len(lines)):
                    next_stripped = lines[j].rstrip()
                    if next_stripped == "" or next_stripped.startswith("#"):
                        continue
                    if re.match(r"^[A-Z_][A-Z0-9_]*\s*[+=]", next_stripped):
                        break
                    has_next = True
                    break

                if has_next and not stripped.endswith("\\"):
                    fixed_lines.append(stripped + " \\")
                else:
                    fixed_lines.append(stripped)
            else:
                fixed_lines.append(line)
        else:
            fixed_lines.append(line)

        i += 1

    with open(filepath, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(fixed_lines))
        if not content.endswith("\n"):
            f.write("\n")


def main() -> None:
    script_dir = os.path.dirname(os.path.abspath(__file__))
    pro_files = [
        os.path.join(script_dir, name)
        for name in os.listdir(script_dir)
        if name.endswith(".pri") and name != "awm_common_base.pri"
        and not name.startswith("awm_qmake_") and name != "AWorldMagic.subdirs.pri"
    ]
    print(f"Found {len(pro_files)} module .pri files in common/")
    for filepath in sorted(pro_files):
        fix_pro_file(filepath)
        print(f"Fixed: {os.path.basename(filepath)}")
    print("Done!")


if __name__ == "__main__":
    main()
