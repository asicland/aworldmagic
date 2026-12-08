# Copy the VS2026 solution into build/win11 and retarget it for VS2022 (v143).
# Reads build/vs2026 only. Writes only under build/win11.
#
#   py -3 build/win11/vs2026_solution_sync.py
#   py -3 build/win11/vs2026_solution_sync.py --dry-run

from __future__ import annotations

import argparse
import re
import shutil
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

WIN11 = Path(__file__).resolve().parent
VS2026 = WIN11.parent / "vs2026"
SLNX = VS2026 / "AWorldMagic.slnx"
SLN = WIN11 / "AWorldMagic.sln"

CPP_PROJECT_TYPE = "{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}"
FOLDER_PROJECT_TYPE = "{2150E333-8FDC-42A3-9474-1A3956D46DE8}"
SOLUTION_GUID = "{E8F0A1B2-C3D4-5678-9ABC-DEF012345678}"

# Stable solution-folder GUIDs already used by build/win11/AWorldMagic.sln.
FOLDER_GUIDS = {
    "/MainApplication/": "02EA681E-C7D8-13C7-8484-4AC65E1B71E8",
    "/MainApplication/AppQt/": "7F0B9F48-A05C-4E43-A416-7EE03064796B",
    "/MainApplication/Models/": "F9ED8738-F97B-497D-96C1-73060E87F8DA",
    "/MainApplication/MVVM/": "BDDC12E1-0C6F-4D32-A89A-96751B0CE87C",
    "/MainApplication/UI/": "753A3D1D-91DB-4655-B0D6-DC72149EC461",
    "/OpenSource/": "A1B2C3D4-E5F6-7890-ABCD-EF1234567890",
    "/OpenSource/QXlsx/": "B2C3D4E5-F6A7-8901-BCDE-F12345678901",
}

SKIP_DIR_NAMES = {"x64", "Debug", "Release", "Win32", ".vs", "ipch"}
COPY_SUFFIXES = {
    ".vcxproj",
    ".filters",
    ".props",
    ".cpp",
    ".h",
    ".hpp",
    ".hxx",
    ".c",
    ".cc",
    ".inl",
    ".def",
    ".rc",
    ".qrc",
    ".ui",
}

STDEXT_COMMENT = (
    "    Changed: 23.09.2026 — win11/MSVC 14.38: define stdext=stdext so QXlsx\n"
    "    xlsxglobal.h skips `#define stdext ::std` before <iterator> (C2061).\n"
)

PROJECT_CONFIG_RE = re.compile(r'<ProjectConfiguration Include="([^"|]+)\|([^"]+)"')
PROJECT_NAME_RE = re.compile(r"<ProjectName>([^<]+)</ProjectName>")
SLN_PROJECT_RE = re.compile(
    r'Project\("\{[^}]+\}"\) = "([^"]+)", "([^"]+)"'
)


def assert_win11(path: Path) -> Path:
    resolved = path.resolve()
    resolved.relative_to(WIN11)
    try:
        resolved.relative_to(VS2026)
    except ValueError:
        return resolved
    raise SystemExit(f"Refusing to write inside vs2026: {resolved}")


def read_text(path: Path) -> str:
    with path.open("r", encoding="utf-8", newline="") as handle:
        return handle.read()


def write_text(path: Path, text: str) -> None:
    dest = assert_win11(path)
    dest.parent.mkdir(parents=True, exist_ok=True)
    with dest.open("w", encoding="utf-8", newline="") as handle:
        handle.write(text)


def braced(guid: str) -> str:
    return "{" + guid.strip().strip("{}").upper() + "}"


def folder_parent(folder_name: str) -> str | None:
    parts = [part for part in folder_name.split("/") if part]
    if len(parts) <= 1:
        return None
    return "/" + "/".join(parts[:-1]) + "/"


def folder_display(folder_name: str) -> str:
    parts = [part for part in folder_name.split("/") if part]
    return parts[-1]


def parse_slnx(path: Path) -> tuple[list[str], list[tuple[ET.Element, str]]]:
    root = ET.parse(path).getroot()
    folders: list[str] = []
    projects: list[tuple[ET.Element, str]] = []

    def walk(node: ET.Element, folder_name: str | None) -> None:
        for child in list(node):
            if child.tag == "Folder":
                name = child.get("Name")
                if not name:
                    raise SystemExit("slnx Folder is missing Name")
                folders.append(name)
                walk(child, name)
            elif child.tag == "Project":
                if not folder_name:
                    raise SystemExit("slnx Project is outside a folder")
                projects.append((child, folder_name))

    walk(root, None)
    return folders, projects


def existing_sln_names(path: Path) -> dict[str, str]:
    if not path.is_file():
        return {}
    names: dict[str, str] = {}
    for match in SLN_PROJECT_RE.finditer(read_text(path)):
        names[match.group(2).replace("/", "\\").lower()] = match.group(1)
    return names


def display_name(vcxproj: Path, sln_rel: str, existing: dict[str, str]) -> str:
    key = sln_rel.replace("/", "\\").lower()
    if key in existing:
        return existing[key]
    match = PROJECT_NAME_RE.search(read_text(vcxproj))
    if match:
        return match.group(1).strip()
    return vcxproj.stem


def project_configs(vcxproj: Path) -> set[tuple[str, str]]:
    return set(PROJECT_CONFIG_RE.findall(read_text(vcxproj)))


def should_copy_file(path: Path) -> bool:
    name = path.name.lower()
    if name.endswith(".user") or name.endswith(".suo"):
        return False
    if name.endswith(".vcxproj.filters"):
        return True
    return path.suffix.lower() in COPY_SUFFIXES


def project_payload(project_dir: Path) -> list[Path]:
    files: list[Path] = []
    for path in sorted(project_dir.iterdir(), key=lambda item: item.name.lower()):
        if path.is_file() and should_copy_file(path):
            files.append(path)
    return files


def shared_payload() -> list[Path]:
    files: list[Path] = []
    directory_props = VS2026 / "Directory.Build.props"
    if directory_props.is_file():
        files.append(directory_props)
    third_party = VS2026 / "ThirdParty"
    if third_party.is_dir():
        for path in sorted(third_party.iterdir(), key=lambda item: item.name.lower()):
            if path.is_file() and path.suffix.lower() == ".props":
                files.append(path)
    return files


def retarget_toolset(text: str) -> str:
    return text.replace(
        "<PlatformToolset>v145</PlatformToolset>",
        "<PlatformToolset>v143</PlatformToolset>",
    )


def insert_stdext_comment(text: str) -> str:
    if "define stdext=stdext so QXlsx" in text:
        return text
    needle = "Added: 02.09.2026\n"
    if needle not in text:
        return text
    return text.replace(needle, needle + STDEXT_COMMENT, 1)


def patch_qxlsx_compile(text: str) -> str:
    text = insert_stdext_comment(text)
    old = "QT_DEPRECATED_WARNINGS;QXlsx_SHAREDLIB;QXlsx_EXPORTS;"
    new = "stdext=stdext;" + old
    if "stdext=stdext;" not in text:
        if old not in text:
            raise SystemExit("QXlsxCompile.props is missing the expected preprocessor list")
        text = text.replace(old, new)
    return text


def patch_qxlsx_consumer(text: str) -> str:
    text = insert_stdext_comment(text)
    old = (
        "<PreprocessorDefinitions>QXlsx_SHAREDLIB;"
        "%(PreprocessorDefinitions)</PreprocessorDefinitions>"
    )
    new = (
        "<PreprocessorDefinitions>stdext=stdext;QXlsx_SHAREDLIB;"
        "%(PreprocessorDefinitions)</PreprocessorDefinitions>"
    )
    if "stdext=stdext;" not in text:
        if old not in text:
            raise SystemExit("QXlsxConsumer.props is missing the expected preprocessor list")
        text = text.replace(old, new)
    return text


def transform_copied_text(rel: Path, text: str) -> str:
    posix = rel.as_posix()
    if posix.endswith(".vcxproj"):
        return retarget_toolset(text)
    if posix == "ThirdParty/QXlsxCompile.props":
        return patch_qxlsx_compile(text)
    if posix == "ThirdParty/QXlsxConsumer.props":
        return patch_qxlsx_consumer(text)
    return text


def win11_project_dirs() -> list[Path]:
    found: list[Path] = []
    for path in WIN11.rglob("*.vcxproj"):
        if any(part in SKIP_DIR_NAMES for part in path.relative_to(WIN11).parts):
            continue
        found.append(path.parent)
    return found


def orphan_project_dirs(kept_dirs: set[str]) -> list[Path]:
    orphans: list[Path] = []
    for directory in win11_project_dirs():
        rel = directory.relative_to(WIN11).as_posix()
        if rel not in kept_dirs:
            orphans.append(directory)
    orphans.sort(key=lambda path: len(path.parts), reverse=True)
    return orphans


def config_lines(guid: str, configs: set[tuple[str, str]]) -> list[str]:
    lines: list[str] = []
    for configuration in ("Debug", "Release"):
        if (configuration, "x64") not in configs:
            raise SystemExit(f"{guid} has no {configuration}|x64 configuration")
        for solution_platform, mapped in (
            ("Any CPU", f"{configuration}|x64"),
            ("x64", f"{configuration}|x64"),
        ):
            lines.append(f"\t\t{guid}.{configuration}|{solution_platform}.ActiveCfg = {mapped}")
            lines.append(f"\t\t{guid}.{configuration}|{solution_platform}.Build.0 = {mapped}")
        if (configuration, "Win32") in configs:
            mapped = f"{configuration}|Win32"
            lines.append(f"\t\t{guid}.{configuration}|x86.ActiveCfg = {mapped}")
            lines.append(f"\t\t{guid}.{configuration}|x86.Build.0 = {mapped}")
        else:
            lines.append(f"\t\t{guid}.{configuration}|x86.ActiveCfg = {configuration}|x64")
    return lines


def build_sln(
    folders: list[str],
    projects: list[dict[str, object]],
) -> str:
    lines = [
        "",
        "Microsoft Visual Studio Solution File, Format Version 12.00",
        "# Visual Studio Version 17",
        "VisualStudioVersion = 17.14.36127.28",
        "MinimumVisualStudioVersion = 10.0.40219.1",
    ]
    folder_ids: dict[str, str] = {}
    for folder_name in folders:
        guid = braced(FOLDER_GUIDS.get(folder_name, stable_folder_guid(folder_name)))
        folder_ids[folder_name] = guid
        lines.append(
            f'Project("{FOLDER_PROJECT_TYPE}") = "{folder_display(folder_name)}", '
            f'"{folder_display(folder_name)}", "{guid}"'
        )
        lines.append("EndProject")

    config_body: list[str] = []
    nested: list[str] = []
    for folder_name, guid in folder_ids.items():
        parent = folder_parent(folder_name)
        if parent:
            nested.append(f"\t\t{guid} = {folder_ids[parent]}")

    for project in projects:
        guid = str(project["guid"])
        lines.append(
            f'Project("{CPP_PROJECT_TYPE}") = "{project["name"]}", '
            f'"{project["sln_path"]}", "{guid}"'
        )
        lines.append("EndProject")
        config_body.extend(config_lines(guid, project["configs"]))  # type: ignore[arg-type]
        nested.append(f"\t\t{guid} = {folder_ids[str(project['folder'])]}")

    lines.append("Global")
    lines.append("\tGlobalSection(SolutionConfigurationPlatforms) = preSolution")
    for configuration in ("Debug", "Release"):
        for platform in ("Any CPU", "x64", "x86"):
            lines.append(f"\t\t{configuration}|{platform} = {configuration}|{platform}")
    lines.append("\tEndGlobalSection")
    lines.append("\tGlobalSection(ProjectConfigurationPlatforms) = postSolution")
    lines.extend(config_body)
    lines.append("\tEndGlobalSection")
    lines.append("\tGlobalSection(SolutionProperties) = preSolution")
    lines.append("\t\tHideSolutionNode = FALSE")
    lines.append("\tEndGlobalSection")
    lines.append("\tGlobalSection(NestedProjects) = preSolution")
    lines.extend(nested)
    lines.append("\tEndGlobalSection")
    lines.append("\tGlobalSection(ExtensibilityGlobals) = postSolution")
    lines.append(f"\t\tSolutionGuid = {SOLUTION_GUID}")
    lines.append("\tEndGlobalSection")
    lines.append("EndGlobal")
    lines.append("")
    return "\n".join(lines)


def stable_folder_guid(folder_name: str) -> str:
    import uuid

    return str(uuid.uuid5(uuid.NAMESPACE_URL, "awm-win11-sln:" + folder_name))


def collect() -> tuple[list[tuple[Path, Path]], list[Path], str]:
    if not SLNX.is_file():
        raise SystemExit(f"Missing solution source: {SLNX}")
    folders, project_nodes = parse_slnx(SLNX)
    existing_names = existing_sln_names(SLN)
    copies: list[tuple[Path, Path]] = []
    kept_dirs: set[str] = set()
    sln_projects: list[dict[str, object]] = []

    for node, folder_name in project_nodes:
        rel = node.get("Path")
        project_id = node.get("Id")
        if not rel or not project_id:
            raise SystemExit("slnx Project is missing Path or Id")
        source = VS2026 / Path(rel)
        if not source.is_file():
            raise SystemExit(f"slnx project file is missing: {source}")
        project_dir = source.parent
        kept_dirs.add(project_dir.relative_to(VS2026).as_posix())
        for payload in project_payload(project_dir):
            dest = WIN11 / payload.relative_to(VS2026)
            copies.append((payload, dest))
        sln_rel = str(Path(rel)).replace("/", "\\")
        sln_projects.append(
            {
                "name": display_name(source, sln_rel, existing_names),
                "sln_path": sln_rel,
                "guid": braced(project_id),
                "folder": folder_name,
                "configs": project_configs(source),
            }
        )

    for payload in shared_payload():
        copies.append((payload, WIN11 / payload.relative_to(VS2026)))

    # Directory.Build.props and ThirdParty are not project directories.
    orphans = orphan_project_dirs(kept_dirs)
    sln_text = build_sln(folders, sln_projects)
    return copies, orphans, sln_text


def apply_copy(source: Path, dest: Path, dry_run: bool) -> str:
    rel = dest.relative_to(WIN11)
    original = read_text(source)
    updated = transform_copied_text(rel, original)
    action = "COPY"
    if updated != original:
        if rel.as_posix().endswith(".vcxproj"):
            action = "RETARGET"
        elif "QXlsx" in rel.name:
            action = "PATCH"
    if not dry_run:
        if updated == original:
            assert_win11(dest)
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, dest)
        else:
            write_text(dest, updated)
    return f"{action} {rel.as_posix()}"


def main() -> int:
    parser = argparse.ArgumentParser(description="Sync build/vs2026 into build/win11 for VS2022.")
    parser.add_argument("--dry-run", action="store_true", help="Print actions without writing.")
    args = parser.parse_args()

    copies, orphans, sln_text = collect()
    print(f"source {VS2026}")
    print(f"dest   {WIN11}")
    for source, dest in copies:
        print(apply_copy(source, dest, args.dry_run))
    for directory in orphans:
        print(f"DELETE {directory.relative_to(WIN11).as_posix()}")
        if not args.dry_run:
            shutil.rmtree(assert_win11(directory))
    print("WRITE AWorldMagic.sln")
    if not args.dry_run:
        write_text(SLN, sln_text)
    print(f"projects copied: {len({src.parent for src, _dest in copies if src.suffix == '.vcxproj'})}")
    print(f"files: {len(copies)}")
    print(f"orphans: {len(orphans)}")
    print("dry-run" if args.dry_run else "wrote build/win11 only")
    return 0


if __name__ == "__main__":
    sys.exit(main())
