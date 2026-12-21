#!/usr/bin/env python3
"""Build Asicland Bus Model absDef pages from the ROA library.

Moves each If_* leaf to <bus>/overview.html, writes sibling pages whose
tables are the resolved wire ports (extends chain, child presence wins),
and updates nav.json plus the manual index links.

Does not run generate_pages.py.
"""
from __future__ import annotations

import html
import re
import sys
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path

from asset_version import MANUAL_JS_VERSION

MANUAL_ROOT = Path(__file__).resolve().parent.parent
BUS_DIR = MANUAL_ROOT / "asicland-bus-model"
DEFAULT_LIBRARY = Path(
    r"D:/Asicland/github/awm-prj/awm_prj_roa/roa_awm/library/asicland"
)
FOOTER_DATE = "2026-12-18"

PAD_SUFFIXES = ("_I", "_OE", "_DS", "_PUE", "_PDE", "_O")
PAD_MASTER = {s: ("in" if s == "_O" else "out") for s in PAD_SUFFIXES}
PAD_SLAVE = {s: ("out" if s == "_O" else "in") for s in PAD_SUFFIXES}
GROUP_MASTER = "out (I, OE, DS, PUE, PDE); in (O)"
GROUP_SLAVE = "in (I, OE, DS, PUE, PDE); out (O)"

AHB_RTL = [
    "all",
    "haddr",
    "hburst",
    "hmastlock",
    "hprot",
    "hrdata",
    "hready",
    "hreadyout",
    "hresp",
    "hsel",
    "hsize",
    "htrans",
    "hwdata",
    "hwrite",
    "no_hmastlock",
]
APB_ABSDEF_VERSIONS = [
    "1.0",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "last",
]
APB_RTL = [
    "all",
    "1.0",
    "core",
    "dec_r",
    "dec_r_0",
    "dec_r_0_4",
    "dec_r_1",
    "dec_r_2",
    "dec_r_3",
    "dec_r_4",
    "paddr",
    "penable",
    "pprot",
    "prdata",
    "pready",
    "psel",
    "pslverr",
    "pstrb",
    "pwdata",
    "pwrite",
]


@dataclass
class Port:
    logical: str
    width: str
    master_dir: str
    slave_dir: str
    master_presence: str
    slave_presence: str
    default: str
    introduced_name: str
    introduced_version: str


@dataclass
class AbsDef:
    library: str
    name: str
    version: str
    vendor: str
    bus_vendor: str
    bus_library: str
    bus_name: str
    bus_version: str
    extends: tuple[str, str, str, str] | None  # vendor, library, name, version
    ports: list[tuple[str, dict]]


@dataclass
class SimplePage:
    name: str
    version: str
    with_version: bool = False


@dataclass
class MultiPage:
    title: str
    sections: list[tuple[str, str]]
    stem: str = ""
    local_ports: bool = False


@dataclass
class Bus:
    library: str
    folder: str
    title: str
    group_pins: bool
    pages: list[SimplePage | MultiPage]


@dataclass
class BuiltPage:
    bus: Bus
    title: str
    stem: str
    sections: list[tuple[str, str]]  # name, version
    multi: bool
    local_ports: bool = False


BUSES: list[Bus] = [
    Bus(
        "if_pad",
        "if-pad",
        "If_pad",
        True,
        [
            SimplePage("absdef_cpu", "1.0"),
            MultiPage(
                "absdef_ip[N]",
                [],
                stem="absdef-ip",
                local_ports=True,
            ),
            SimplePage("gpio", "1.0"),
            SimplePage("qspi", "1.0"),
            SimplePage("spi_dual", "1.0"),
            SimplePage("uart", "1.0"),
        ],
    ),
    Bus(
        "if_reset",
        "if-reset",
        "If_reset",
        False,
        [
            SimplePage("absdef_system", "1.0"),
            SimplePage("absdef_cpu", "1.0"),
            MultiPage(
                "absdef_ip[N]",
                [],
                stem="absdef-ip",
                local_ports=True,
            ),
            SimplePage("gpio", "1.0"),
            SimplePage("qspi", "1.0"),
            SimplePage("spi_dual", "1.0"),
            SimplePage("uart", "1.0"),
        ],
    ),
    Bus(
        "if_clock",
        "if-clock",
        "If_clock",
        False,
        [
            SimplePage("absdef_system", "1.0"),
            SimplePage("absdef_cpu", "1.0"),
            MultiPage(
                "absdef_ip[N]",
                [],
                stem="absdef-ip",
                local_ports=True,
            ),
            SimplePage("gpio", "1.0"),
            SimplePage("qspi", "1.0"),
            SimplePage("spi_dual", "1.0"),
            SimplePage("uart", "1.0"),
        ],
    ),
    Bus(
        "if_intr",
        "if-intr",
        "If_intr",
        False,
        [
            MultiPage(
                "absdef_ip[N]",
                [],
                stem="absdef-ip",
                local_ports=True,
            ),
            SimplePage("gpio", "1.0"),
            SimplePage("uart", "1.0"),
        ],
    ),
    Bus(
        "if_ahb",
        "if-ahb",
        "If_ahb",
        False,
        [SimplePage("ahb3lite_absdef", "1.0")]
        + [SimplePage("ahb3lite_rtl", version, True) for version in AHB_RTL],
    ),
    Bus(
        "if_apb",
        "if-apb",
        "If_apb",
        False,
        [MultiPage("apb4_absdef", [("apb4_absdef", version) for version in APB_ABSDEF_VERSIONS])]
        + [SimplePage("apb4_rtl", version, True) for version in APB_RTL],
    ),
]


def local_name(tag: str) -> str:
    return tag.rsplit("}", 1)[-1]


def child(el: ET.Element, name: str) -> ET.Element | None:
    for item in el:
        if local_name(item.tag) == name:
            return item
    return None


def child_text(el: ET.Element, name: str) -> str:
    found = child(el, name)
    if found is None or found.text is None:
        return ""
    return found.text.strip()


def vlnv(vendor: str, library: str, name: str, version: str) -> str:
    return f"{vendor}:{library}:{name}:{version}"


def esc(text: str) -> str:
    return html.escape(text, quote=True)


def file_stem(name: str, version: str, with_version: bool) -> str:
    stem = name.replace("_", "-")
    if with_version:
        stem += "-" + version.replace("_", "-")
    return stem


def section_id(name: str, version: str) -> str:
    raw = f"{name}-{version}".replace("_", "-").replace(".", "-")
    return "sec-" + raw


def load_library(library_root: Path) -> dict[tuple[str, str, str], AbsDef]:
    found: dict[tuple[str, str, str], AbsDef] = {}
    for path in library_root.rglob("*.xml"):
        root = ET.parse(path).getroot()
        if local_name(root.tag) != "abstractionDefinition":
            continue
        library = child_text(root, "library")
        name = child_text(root, "name")
        version = child_text(root, "version")
        bus = child(root, "busType")
        extends_el = child(root, "extends")
        extends = None
        if extends_el is not None:
            extends = (
                extends_el.get("vendor") or "",
                extends_el.get("library") or "",
                extends_el.get("name") or "",
                extends_el.get("version") or "",
            )
        ports: list[tuple[str, dict]] = []
        ports_el = child(root, "ports")
        if ports_el is not None:
            for port_el in ports_el:
                if local_name(port_el.tag) != "port":
                    continue
                logical = child_text(port_el, "logicalName")
                wire = child(port_el, "wire")
                spec = {
                    "width": "",
                    "master_dir": "",
                    "slave_dir": "",
                    "master_presence": "",
                    "slave_presence": "",
                    "default": "",
                }
                if wire is not None:
                    spec["default"] = child_text(wire, "defaultValue")
                    for side, prefix in (("onMaster", "master"), ("onSlave", "slave")):
                        side_el = child(wire, side)
                        if side_el is None:
                            continue
                        spec[f"{prefix}_dir"] = child_text(side_el, "direction")
                        spec[f"{prefix}_presence"] = child_text(side_el, "presence")
                        width = child_text(side_el, "width")
                        if width and not spec["width"]:
                            spec["width"] = width
                        elif width and spec["width"] and width != spec["width"]:
                            spec["width"] = f"{spec['width']} / {width}"
                ports.append((logical, spec))
        item = AbsDef(
            library=library,
            name=name,
            version=version,
            vendor=child_text(root, "vendor") or "asicland",
            bus_vendor=(bus.get("vendor") if bus is not None else "") or "",
            bus_library=(bus.get("library") if bus is not None else "") or "",
            bus_name=(bus.get("name") if bus is not None else "") or "",
            bus_version=(bus.get("version") if bus is not None else "") or "",
            extends=extends,
            ports=ports,
        )
        key = (library, name, version)
        if key in found:
            raise SystemExit(f"Duplicate absDef {key}")
        found[key] = item
    return found


def resolve_ports(
    catalog: dict[tuple[str, str, str], AbsDef],
    item: AbsDef,
    seen: set[tuple[str, str, str]] | None = None,
) -> list[Port]:
    if seen is None:
        seen = set()
    key = (item.library, item.name, item.version)
    if key in seen:
        raise SystemExit(f"Extends cycle at {key}")
    seen.add(key)
    ordered: list[Port] = []
    by_name: dict[str, Port] = {}
    if item.extends is not None:
        _vendor, library, name, version = item.extends
        parent = catalog.get((library, name, version))
        if parent is None:
            raise SystemExit(f"{key} extends missing {item.extends}")
        for port in resolve_ports(catalog, parent, seen):
            ordered.append(port)
            by_name[port.logical] = port
    for logical, spec in item.ports:
        if logical in by_name:
            previous = by_name[logical]
            updated = Port(
                logical=logical,
                width=spec["width"] or previous.width,
                master_dir=spec["master_dir"] or previous.master_dir,
                slave_dir=spec["slave_dir"] or previous.slave_dir,
                master_presence=spec["master_presence"] or previous.master_presence,
                slave_presence=spec["slave_presence"] or previous.slave_presence,
                default=spec["default"] or previous.default,
                introduced_name=previous.introduced_name,
                introduced_version=previous.introduced_version,
            )
            by_name[logical] = updated
            ordered = [updated if port.logical == logical else port for port in ordered]
        else:
            created = Port(
                logical=logical,
                width=spec["width"],
                master_dir=spec["master_dir"],
                slave_dir=spec["slave_dir"],
                master_presence=spec["master_presence"],
                slave_presence=spec["slave_presence"],
                default=spec["default"],
                introduced_name=item.name,
                introduced_version=item.version,
            )
            by_name[logical] = created
            ordered.append(created)
    return ordered


def presence_text(port: Port) -> str:
    if port.master_presence == port.slave_presence:
        return port.master_presence
    return f"{port.master_presence} / {port.slave_presence}"


VISIBLE_PRESENCE = {"optional", "required"}


def keeps_full_catalog(name: str) -> bool:
    """absdef_* and *_absdef pages list every logical, including illegal."""
    return name.startswith("absdef") or name.endswith("_absdef")


def page_shows_all_ports(page: BuiltPage) -> bool:
    if page.local_ports:
        return True
    return all(keeps_full_catalog(name) for name, _version in page.sections)


def row_is_active(presence: str) -> bool:
    """Keep a row only when every side is optional or required."""
    parts = [part.strip() for part in presence.split("/")]
    return bool(parts) and all(part in VISIBLE_PRESENCE for part in parts)


def without_clock_enables(rows: list[Row], library: str) -> list[Row]:
    """Drop If_clock enable logicals. uart0_pclk_en and uart[N]_pclk_en both end with _en."""
    if library != "if_clock":
        return rows
    return [row for row in rows if not row.logical.endswith("_en")]


def stem_of(logical: str) -> tuple[str, str] | None:
    for suffix in PAD_SUFFIXES:
        if logical.endswith(suffix):
            return logical[: -len(suffix)], suffix
    return None


@dataclass
class Row:
    logical: str
    width: str
    master: str
    slave: str
    presence: str
    default: str
    introduced_name: str
    introduced_version: str
    grouped: bool = False


def local_ports(
    catalog: dict[tuple[str, str, str], AbsDef],
    item: AbsDef,
) -> list[Port]:
    """Wire ports this absDef declares that no parent absDef defines."""
    parent_names: set[str] = set()
    if item.extends is not None:
        _vendor, library, name, version = item.extends
        parent = catalog.get((library, name, version))
        if parent is None:
            raise SystemExit(f"{item.library}:{item.name}:{item.version} extends missing {item.extends}")
        parent_names = {port.logical for port in resolve_ports(catalog, parent)}
    declared: list[Port] = []
    for logical, spec in item.ports:
        if logical in parent_names:
            continue
        declared.append(
            Port(
                logical=logical,
                width=spec["width"],
                master_dir=spec["master_dir"],
                slave_dir=spec["slave_dir"],
                master_presence=spec["master_presence"],
                slave_presence=spec["slave_presence"],
                default=spec["default"],
                introduced_name=item.name,
                introduced_version=item.version,
            )
        )
    return declared


def rows_for(ports: list[Port], group_pins: bool) -> tuple[list[Row], int]:
    by_name = {port.logical: port for port in ports}
    emitted: set[str] = set()
    rows: list[Row] = []
    ungrouped = 0
    for port in ports:
        if port.logical in emitted:
            continue
        parsed = stem_of(port.logical) if group_pins else None
        if parsed is None:
            rows.append(
                Row(
                    port.logical,
                    port.width,
                    port.master_dir,
                    port.slave_dir,
                    presence_text(port),
                    port.default,
                    port.introduced_name,
                    port.introduced_version,
                )
            )
            emitted.add(port.logical)
            if group_pins:
                ungrouped += 1
            continue
        stem, _suffix = parsed
        members: dict[str, Port] = {}
        complete = True
        for suffix in PAD_SUFFIXES:
            member = by_name.get(stem + suffix)
            if member is None:
                complete = False
                break
            members[suffix] = member
        ref = members.get(PAD_SUFFIXES[0])
        consistent = complete and ref is not None
        if consistent and ref is not None:
            for suffix, member in members.items():
                if (
                    member.width,
                    member.master_presence,
                    member.slave_presence,
                    member.default,
                    member.introduced_name,
                    member.introduced_version,
                ) != (
                    ref.width,
                    ref.master_presence,
                    ref.slave_presence,
                    ref.default,
                    ref.introduced_name,
                    ref.introduced_version,
                ):
                    consistent = False
                if member.master_dir != PAD_MASTER[suffix] or member.slave_dir != PAD_SLAVE[suffix]:
                    consistent = False
        if not consistent or ref is None:
            rows.append(
                Row(
                    port.logical,
                    port.width,
                    port.master_dir,
                    port.slave_dir,
                    presence_text(port),
                    port.default,
                    port.introduced_name,
                    port.introduced_version,
                )
            )
            emitted.add(port.logical)
            ungrouped += 1
            continue
        rows.append(
            Row(
                f"{stem}_{{I,OE,DS,PUE,PDE,O}}",
                ref.width,
                GROUP_MASTER,
                GROUP_SLAVE,
                presence_text(ref),
                ref.default,
                ref.introduced_name,
                ref.introduced_version,
                True,
            )
        )
        for suffix in PAD_SUFFIXES:
            emitted.add(stem + suffix)
    return rows, ungrouped


def built_pages(bus: Bus) -> list[BuiltPage]:
    pages: list[BuiltPage] = []
    for spec in bus.pages:
        if isinstance(spec, SimplePage):
            title = f"{spec.name}:{spec.version}" if spec.with_version else spec.name
            stem = file_stem(spec.name, spec.version, spec.with_version)
            pages.append(BuiltPage(bus, title, stem, [(spec.name, spec.version)], False))
        else:
            stem = spec.stem or file_stem(spec.sections[0][0], "", False)
            pages.append(
                BuiltPage(bus, spec.title, stem, list(spec.sections), True, spec.local_ports)
            )
    return pages


def location_index(pages: list[BuiltPage]) -> dict[tuple[str, str, str], tuple[str, str]]:
    """(library, name, version) -> (ko filename, anchor including # or '')."""
    index: dict[tuple[str, str, str], tuple[str, str]] = {}
    for page in pages:
        for name, version in page.sections:
            if page.multi and not page.local_ports:
                anchor = "#" + section_id(name, version)
            else:
                anchor = ""
            index[(page.bus.library, name, version)] = (page.stem + ".html", anchor)
    return index


def discover_ip_family(
    catalog: dict[tuple[str, str, str], AbsDef],
    library: str,
) -> list[tuple[str, str]]:
    """Every absdef_ip[N]:1.0 in one bus library, ordered by N."""
    found: list[tuple[int, str, str]] = []
    for (lib, name, version), _item in catalog.items():
        if lib != library:
            continue
        match = re.fullmatch(r"absdef_ip(\d+)", name)
        if match is None:
            continue
        if version != "1.0":
            raise SystemExit(f"{library}:{name}:{version} is outside the absdef_ip[N]:1.0 pattern")
        found.append((int(match.group(1)), name, version))
    found.sort()
    if not found:
        raise SystemExit(f"No absdef_ip[N] in {library}")
    return [(name, version) for _index, name, version in found]


def generalize_index(logical: str, index: int) -> str:
    """Replace the IP index in a logical name. uart0_pclk with index 0 becomes uart[N]_pclk."""
    match = re.search(r"\d+", logical)
    if match is None or int(match.group(0)) != index:
        raise SystemExit(f"Port {logical} does not start its numbers with index {index}")
    return logical[: match.start()] + "[N]" + logical[match.end() :]


def assert_ip_chain(items: list[AbsDef]) -> None:
    first = items[0]
    bus = (first.bus_vendor, first.bus_library, first.bus_name, first.bus_version)
    for item in items[1:]:
        if (item.bus_vendor, item.bus_library, item.bus_name, item.bus_version) != bus:
            raise SystemExit(f"{item.library}:{item.name} busType differs from {first.name}")
    for previous, item in zip(items, items[1:]):
        if item.extends is None or item.extends[1:] != (item.library, previous.name, previous.version):
            raise SystemExit(f"{item.library}:{item.name} does not extend {previous.name}")


def pattern_local_ports(
    catalog: dict[tuple[str, str, str], AbsDef],
    library: str,
    sections: list[tuple[str, str]],
) -> list[Port]:
    """Local ports shared by every absdef_ip[N], with the index written as [N]."""
    items = [catalog[(library, name, version)] for name, version in sections]
    assert_ip_chain(items)
    signatures: list[list[tuple]] = []
    for item in items:
        index = int(item.name[len("absdef_ip") :])
        signature = []
        for port in local_ports(catalog, item):
            signature.append(
                (
                    generalize_index(port.logical, index),
                    port.width,
                    port.master_dir,
                    port.slave_dir,
                    port.master_presence,
                    port.slave_presence,
                    port.default,
                )
            )
        signatures.append(signature)
    for item, signature in zip(items[1:], signatures[1:]):
        if signature != signatures[0]:
            raise SystemExit(
                f"{item.library}:{item.name} local ports differ from {items[0].name} after [N] substitution"
            )
    index0 = int(items[0].name[len("absdef_ip") :])
    patterned: list[Port] = []
    for port in local_ports(catalog, items[0]):
        patterned.append(
            Port(
                logical=generalize_index(port.logical, index0),
                width=port.width,
                master_dir=port.master_dir,
                slave_dir=port.slave_dir,
                master_presence=port.master_presence,
                slave_presence=port.slave_presence,
                default=port.default,
                introduced_name=port.introduced_name,
                introduced_version=port.introduced_version,
            )
        )
    return patterned


def code_link(
    vendor: str,
    library: str,
    name: str,
    version: str,
    lang: str,
    locations: dict[tuple[str, str, str], tuple[str, str]],
    current_file: str,
    current_anchor: str,
) -> str:
    label = esc(vlnv(vendor, library, name, version))
    target = locations.get((library, name, version))
    if target is None or vendor != "asicland":
        return f"<code>{label}</code>"
    filename, anchor = target
    if lang == "en":
        filename = filename.replace(".html", ".en.html")
    href_anchor = anchor
    if filename == current_file and href_anchor == current_anchor:
        return f"<code>{label}</code>"
    if filename == current_file:
        href = href_anchor or filename
    else:
        href = filename + href_anchor
    return f'<a href="{esc(href)}"><code>{label}</code></a>'


def intro_html(
    item: AbsDef,
    lang: str,
    locations: dict[tuple[str, str, str], tuple[str, str]],
    current_file: str,
    current_anchor: str,
    group_pins: bool,
    local_only: bool,
    active_only: bool = False,
) -> str:
    bus = code_link(
        item.bus_vendor,
        item.bus_library,
        item.bus_name,
        item.bus_version,
        lang,
        locations,
        current_file,
        current_anchor,
    )
    own = f"<code>{esc(vlnv(item.vendor, item.library, item.name, item.version))}</code>"
    if item.extends is None:
        if lang == "ko":
            extends = "이 absDef는 다른 absDef를 extends하지 않습니다."
            resolved = "아래 표는 이 파일에 선언된 wire port입니다."
        else:
            extends = "This absDef does not extend another absDef."
            resolved = "The table lists the wire ports declared in this file."
    else:
        vendor, library, name, version = item.extends
        link = code_link(
            vendor, library, name, version, lang, locations, current_file, current_anchor
        )
        if lang == "ko":
            extends = f"이 absDef는 {link}을 extends합니다."
            resolved = (
                "아래 표는 extends로 물려받은 wire port를 모두 펼친 뒤, "
                "이 파일이 다시 적은 presence를 덮어쓴 결과입니다."
            )
        else:
            extends = f"This absDef extends {link}."
            resolved = (
                "The table expands every inherited wire port, then applies "
                "presence written again in this file."
            )
    if local_only:
        if lang == "ko":
            resolved = "아래 표는 부모 absDef에 없는 wire port, 즉 이 파일에서 선언한 포트입니다."
        else:
            resolved = "The table lists wire ports that no parent absDef defines. They are declared in this file."
    if active_only:
        if lang == "ko":
            resolved = (
                "아래 표는 presence가 optional 또는 required인 wire port만 보여 줍니다. "
                "illegal은 넣지 않습니다."
            )
        else:
            resolved = (
                "The table lists only wire ports whose presence is optional or required. "
                "illegal ports are omitted."
            )
    if lang == "ko":
        head = f"<p>{own} absDef입니다. busType은 {bus}입니다. {extends}</p>"
        if local_only:
            body = f"<p>{resolved}</p>"
        else:
            body = (
                f"<p>{resolved} Introduced by는 그 logical을 처음 선언한 absDef입니다.</p>"
            )
        legend = (
            "<p>패드 핀 하나는 여섯 wire port입니다. "
            "<code>_I</code>, <code>_OE</code>, <code>_DS</code>, <code>_PUE</code>, "
            "<code>_PDE</code>는 master <code>out</code> / slave <code>in</code>이고, "
            "<code>_O</code>는 master <code>in</code> / slave <code>out</code>입니다. "
            "표의 한 행이 그 여섯 포트입니다.</p>"
        )
    else:
        head = f"<p>This is the {own} absDef. Its busType is {bus}. {extends}</p>"
        if local_only:
            body = f"<p>{resolved}</p>"
        else:
            body = (
                f"<p>{resolved} Introduced by is the absDef that first declared that logical.</p>"
            )
        legend = (
            "<p>One pad pin is six wire ports. "
            "<code>_I</code>, <code>_OE</code>, <code>_DS</code>, <code>_PUE</code>, and "
            "<code>_PDE</code> are master <code>out</code> / slave <code>in</code>. "
            "<code>_O</code> is master <code>in</code> / slave <code>out</code>. "
            "One table row is those six ports.</p>"
        )
    parts = [head, body]
    if group_pins:
        parts.append(legend)
    return "\n".join(parts)


def table_html(
    rows: list[Row],
    lang: str,
    library: str,
    locations: dict[tuple[str, str, str], tuple[str, str]],
    current_file: str,
    current_anchor: str,
    show_introduced: bool = True,
) -> str:
    body_rows: list[str] = []
    for row in rows:
        introduced = code_link(
            "asicland",
            library,
            row.introduced_name,
            row.introduced_version,
            lang,
            locations,
            current_file,
            current_anchor,
        )
        default_cell = f"<code>{esc(row.default)}</code>" if row.default else ""
        introduced_cell = f"<td>{introduced}</td>" if show_introduced else ""
        body_rows.append(
            "        <tr>"
            f"<td><code>{esc(row.logical)}</code></td>"
            f"<td>{esc(row.width)}</td>"
            f"<td>{esc(row.master)}</td>"
            f"<td>{esc(row.slave)}</td>"
            f"<td><code>{esc(row.presence)}</code></td>"
            f"<td>{default_cell}</td>"
            f"{introduced_cell}"
            "</tr>"
        )
    introduced_header = "<th>Introduced by</th>" if show_introduced else ""
    return (
        "      <table>\n"
        "        <thead><tr>"
        "<th>Logical</th><th>Width</th><th>Master direction</th>"
        "<th>Slave direction</th><th>Presence</th><th>Default</th>"
        f"{introduced_header}"
        "</tr></thead>\n"
        "        <tbody>\n"
        + "\n".join(body_rows)
        + "\n        </tbody>\n"
        "      </table>"
    )


def pattern_intro_html(
    item: AbsDef,
    lang: str,
    locations: dict[tuple[str, str, str], tuple[str, str]],
    current_file: str,
    group_pins: bool,
) -> str:
    bus = code_link(
        item.bus_vendor,
        item.bus_library,
        item.bus_name,
        item.bus_version,
        lang,
        locations,
        current_file,
        "",
    )
    own = f"<code>{esc(vlnv(item.vendor, item.library, 'absdef_ip[N]', item.version))}</code>"
    if item.extends is None:
        parent = ""
    else:
        vendor, library, name, version = item.extends
        parent = code_link(vendor, library, name, version, lang, locations, current_file, "")
    if lang == "ko":
        head = (
            f"<p>{own} absDef입니다. busType은 {bus}입니다. "
            "N은 0부터 늘어날 수 있고, 포트 구성은 같습니다. "
            "이름 안의 번호만 다르므로 표는 그 자리에 <code>[N]</code>을 씁니다.</p>"
        )
        if parent:
            chain = (
                f"<p>N이 0이면 {parent}을 extends합니다. "
                "N이 0보다 크면 바로 앞 번호인 <code>absdef_ip[N-1]</code>을 extends합니다.</p>"
            )
        else:
            chain = (
                "<p>N이 0이면 다른 absDef를 extends하지 않습니다. "
                "N이 0보다 크면 바로 앞 번호인 <code>absdef_ip[N-1]</code>을 extends합니다.</p>"
            )
        body = "<p>아래 표는 부모 absDef에 없는 wire port, 즉 각 번호가 새로 선언한 포트입니다.</p>"
        legend = (
            "<p>패드 핀 하나는 여섯 wire port입니다. "
            "<code>_I</code>, <code>_OE</code>, <code>_DS</code>, <code>_PUE</code>, "
            "<code>_PDE</code>는 master <code>out</code> / slave <code>in</code>이고, "
            "<code>_O</code>는 master <code>in</code> / slave <code>out</code>입니다. "
            "표의 한 행이 그 여섯 포트입니다.</p>"
        )
    else:
        head = (
            f"<p>This is the {own} absDef. Its busType is {bus}. "
            "N starts at 0 and can grow. The ports stay the same and only the index in each name changes, "
            "so the table writes <code>[N]</code> in that place.</p>"
        )
        if parent:
            chain = (
                f"<p>When N is 0, this absDef extends {parent}. "
                "When N is greater than 0, it extends <code>absdef_ip[N-1]</code>.</p>"
            )
        else:
            chain = (
                "<p>When N is 0, this absDef does not extend another absDef. "
                "When N is greater than 0, it extends <code>absdef_ip[N-1]</code>.</p>"
            )
        body = "<p>The table lists wire ports that no parent absDef defines. Each index declares these ports.</p>"
        legend = (
            "<p>One pad pin is six wire ports. "
            "<code>_I</code>, <code>_OE</code>, <code>_DS</code>, <code>_PUE</code>, and "
            "<code>_PDE</code> are master <code>out</code> / slave <code>in</code>. "
            "<code>_O</code> is master <code>in</code> / slave <code>out</code>. "
            "One table row is those six ports.</p>"
        )
    parts = [head, chain, body]
    if group_pins:
        parts.append(legend)
    return "\n".join(parts)


def page_html(
    page: BuiltPage,
    lang: str,
    catalog: dict[tuple[str, str, str], AbsDef],
    locations: dict[tuple[str, str, str], tuple[str, str]],
) -> tuple[str, dict[str, int]]:
    lang_attr = "ko" if lang == "ko" else "en"
    home = "../../index.html" if lang == "ko" else "../../index.en.html"
    ko_name = page.stem + ".html"
    en_name = page.stem + ".en.html"
    current_file = ko_name if lang == "ko" else en_name
    counts: dict[str, int] = {}
    sections_html: list[str] = []
    if page.local_ports:
        item = catalog[(page.bus.library, page.sections[0][0], page.sections[0][1])]
        ports = pattern_local_ports(catalog, page.bus.library, page.sections)
        rows, ungrouped = rows_for(ports, page.bus.group_pins)
        if page.bus.group_pins and ungrouped:
            raise SystemExit(f"{page.bus.library} absdef_ip[N] left {ungrouped} wires ungrouped")
        rows = without_clock_enables(rows, page.bus.library)
        counts["absdef_ip[N]"] = len(rows)
        intro = pattern_intro_html(item, lang, locations, current_file, page.bus.group_pins)
        table = table_html(
            rows,
            lang,
            page.bus.library,
            locations,
            current_file,
            "",
            show_introduced=False,
        )
        intro_indented = "\n".join("      " + line for line in intro.split("\n"))
        sections_html.append(
            f"{intro_indented}\n"
            '      <h2 id="ports">Wire ports (local)</h2>\n'
            f"{table}"
        )
    elif page.multi:
        same_name = len({name for name, _version in page.sections}) == 1
        toc_bits = []
        for index, (name, version) in enumerate(page.sections, start=1):
            label = version if same_name else name
            toc_bits.append(f'<a href="#{section_id(name, version)}">{esc(label)}</a>')
        if same_name:
            if lang == "ko":
                lead = (
                    f"<p><code>{esc(page.title)}</code>는 버전마다 다른 absDef입니다. "
                    "각 절은 그 버전의 wire port입니다.</p>"
                )
            else:
                lead = (
                    f"<p><code>{esc(page.title)}</code> is a different absDef for each version. "
                    "Each section lists that version's wire ports.</p>"
                )
        else:
            if lang == "ko":
                lead = (
                    f"<p><code>{esc(page.title)}</code>는 번호마다 다른 absDef입니다. "
                    "각 절은 그 absDef의 Wire ports (local)입니다. "
                    "부모가 이미 선언한 포트는 넣지 않습니다.</p>"
                )
            else:
                lead = (
                    f"<p><code>{esc(page.title)}</code> is a separate absDef for each index. "
                    "Each section lists that absDef's Wire ports (local). "
                    "Ports already declared by a parent are omitted.</p>"
                )
        sections_html.append("      " + lead)
        sections_html.append('      <p class="error-toc">\n        ' + "\n        ".join(toc_bits) + "\n      </p>")
        for index, (name, version) in enumerate(page.sections, start=1):
            item = catalog[(page.bus.library, name, version)]
            anchor = "#" + section_id(name, version)
            if page.local_ports:
                ports = local_ports(catalog, item)
            else:
                ports = resolve_ports(catalog, item)
            rows, ungrouped = rows_for(ports, page.bus.group_pins)
            if page.bus.group_pins and ungrouped:
                raise SystemExit(f"{page.bus.library} {name}:{version} left {ungrouped} wires ungrouped")
            if not page_shows_all_ports(page):
                rows = [row for row in rows if row_is_active(row.presence)]
            rows = without_clock_enables(rows, page.bus.library)
            counts[f"{name}:{version}"] = len(rows)
            intro = intro_html(
                item,
                lang,
                locations,
                current_file,
                anchor,
                page.bus.group_pins,
                page.local_ports,
                active_only=not page_shows_all_ports(page),
            )
            table = table_html(
                rows,
                lang,
                page.bus.library,
                locations,
                current_file,
                anchor,
                show_introduced=not page.local_ports,
            )
            heading = "Wire ports (local)" if page.local_ports else "Wire ports (inherit)"
            intro_indented = "\n".join("      " + line for line in intro.split("\n"))
            sections_html.append(
                f'      <h2 id="{section_id(name, version)}"><span class="section-num">{index}.</span> '
                f"{esc(name)}:{esc(version)}</h2>\n"
                f"{intro_indented}\n"
                f"      <h3>{heading}</h3>\n"
                f"{table}"
            )
    else:
        name, version = page.sections[0]
        item = catalog[(page.bus.library, name, version)]
        ports = resolve_ports(catalog, item)
        rows, ungrouped = rows_for(ports, page.bus.group_pins)
        if page.bus.group_pins and ungrouped:
            raise SystemExit(f"{page.bus.library} {name}:{version} left {ungrouped} wires ungrouped")
        active_only = not page_shows_all_ports(page)
        if active_only:
            rows = [row for row in rows if row_is_active(row.presence)]
        rows = without_clock_enables(rows, page.bus.library)
        counts[f"{name}:{version}"] = len(rows)
        intro = intro_html(
            item, lang, locations, current_file, "", page.bus.group_pins, False, active_only
        )
        table = table_html(rows, lang, page.bus.library, locations, current_file, "")
        intro_indented = "\n".join("      " + line for line in intro.split("\n"))
        sections_html.append(
            f"{intro_indented}\n"
            '      <h2 id="ports">Wire ports (inherit)</h2>\n'
            f"{table}"
        )
    article = "\n".join(sections_html)
    title = f"{page.title} — {page.bus.title} — AWorldMagic"
    crumb_title = esc(page.title)
    document = f"""<!DOCTYPE html>
<html lang="{lang_attr}">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>{esc(title)}</title>
  <link rel="stylesheet" href="../../assets/css/manual.css">
  <link rel="alternate" hreflang="ko" href="{ko_name}">
  <link rel="alternate" hreflang="en" href="{en_name}">
</head>
<body>
  <aside id="sidebar"></aside>
  <main>
    <nav class="breadcrumb"><a href="{home}">Home</a> &rsaquo; Asicland Bus Model &rsaquo; {esc(page.bus.title)} &rsaquo; {crumb_title}</nav>
    <article>
      <h1>{esc(page.title)}</h1>
{article}
      <footer class="page-footer">AWorldMagic User Manual · {FOOTER_DATE}</footer>
    </article>
  </main>
  <script src="../../assets/js/nav.js?v={MANUAL_JS_VERSION}"></script>
</body>
</html>
"""
    return document, counts


def move_overviews() -> None:
    for bus in BUSES:
        folder = BUS_DIR / bus.folder
        folder.mkdir(parents=True, exist_ok=True)
        for lang_suffix, home_from, home_to in (
            ("", "../index.html", "../../index.html"),
            (".en", "../index.en.html", "../../index.en.html"),
        ):
            source = BUS_DIR / f"{bus.folder}{lang_suffix}.html"
            dest = folder / f"overview{lang_suffix}.html"
            if not source.is_file():
                if not dest.is_file():
                    raise SystemExit(f"Missing overview source {source}")
                continue
            text = source.read_text(encoding="utf-8")
            title = bus.title
            old_crumb = (
                f'<a href="{home_from}">Home</a> &rsaquo; Asicland Bus Model &rsaquo; {title}</nav>'
            )
            new_crumb = (
                f'<a href="{home_to}">Home</a> &rsaquo; Asicland Bus Model &rsaquo; {title} &rsaquo; Overview</nav>'
            )
            if old_crumb not in text:
                raise SystemExit(f"Breadcrumb not found in {source}")
            text = text.replace(old_crumb, "___BREADCRUMB___", 1)
            text = text.replace("../assets/", "../../assets/")
            text = text.replace("../picture/", "../../picture/")
            text = text.replace("../index.html", "../../index.html")
            text = text.replace("../index.en.html", "../../index.en.html")
            text = text.replace("../global-library/", "../../global-library/")
            text = text.replace("___BREADCRUMB___", new_crumb, 1)
            text = text.replace('href="overview.html"', 'href="../overview.html"')
            text = text.replace('href="overview.en.html"', 'href="../overview.en.html"')
            text = text.replace(f'href="{bus.folder}.html"', 'href="overview.html"')
            text = text.replace(f'href="{bus.folder}.en.html"', 'href="overview.en.html"')
            dest.write_text(text, encoding="utf-8", newline="\n")
            source.unlink()
            print(f"Moved {source.name} -> {dest.relative_to(MANUAL_ROOT)}")


def update_index_and_parent_overview() -> None:
    replacements = []
    for bus in BUSES:
        replacements.append(
            (f"asicland-bus-model/{bus.folder}.html", f"asicland-bus-model/{bus.folder}/overview.html")
        )
        replacements.append(
            (
                f"asicland-bus-model/{bus.folder}.en.html",
                f"asicland-bus-model/{bus.folder}/overview.en.html",
            )
        )
    for name in ("index.html", "index.en.html"):
        path = MANUAL_ROOT / name
        text = path.read_text(encoding="utf-8")
        for old, new in replacements:
            text = text.replace(old, new)
        path.write_text(text, encoding="utf-8", newline="\n")
    for name in ("overview.html", "overview.en.html"):
        path = BUS_DIR / name
        text = path.read_text(encoding="utf-8")
        for bus in BUSES:
            text = text.replace(f'href="{bus.folder}.html"', f'href="{bus.folder}/overview.html"')
            text = text.replace(
                f'href="{bus.folder}.en.html"', f'href="{bus.folder}/overview.en.html"'
            )
        path.write_text(text, encoding="utf-8", newline="\n")


def skip_string(text: str, index: int) -> int:
    quote = text[index]
    index += 1
    while index < len(text):
        if text[index] == "\\":
            index += 2
            continue
        if text[index] == quote:
            return index + 1
        index += 1
    raise SystemExit("Unclosed string in nav.json")


def matching_close(text: str, open_index: int, open_ch: str, close_ch: str) -> int:
    depth = 0
    index = open_index
    while index < len(text):
        ch = text[index]
        if ch in "\"'":
            index = skip_string(text, index)
            continue
        if ch == open_ch:
            depth += 1
        elif ch == close_ch:
            depth -= 1
            if depth == 0:
                return index
        index += 1
    raise SystemExit("Unclosed JSON container in nav.json")


def nav_leaf(title: str, href: str) -> str:
    return (
        '            { "title": { "ko": "'
        + title
        + '", "en": "'
        + title
        + '" }, "href": "'
        + href
        + '" }'
    )


def nav_folders() -> str:
    blocks: list[str] = []
    for bus in BUSES:
        lines = [
            "        {",
            f'          "id": "{bus.folder}",',
            f'          "title": {{ "ko": "{bus.title}", "en": "{bus.title}" }},',
            '          "children": [',
        ]
        children = [("Overview", f"asicland-bus-model/{bus.folder}/overview.html")]
        for page in built_pages(bus):
            children.append((page.title, f"asicland-bus-model/{bus.folder}/{page.stem}.html"))
        for index, (title, href) in enumerate(children):
            comma = "," if index < len(children) - 1 else ""
            lines.append(nav_leaf(title, href) + comma)
        lines.append("          ]")
        lines.append("        }")
        blocks.append("\n".join(lines))
    return ",\n".join(blocks)


def update_nav() -> None:
    path = MANUAL_ROOT / "nav.json"
    text = path.read_text(encoding="utf-8")
    marker = '"id": "asicland-bus-model"'
    id_at = text.find(marker)
    if id_at < 0:
        raise SystemExit("asicland-bus-model section missing from nav.json")
    children_key = text.find('"children": [', id_at)
    array_open = text.find("[", children_key)
    array_close = matching_close(text, array_open, "[", "]")
    overview_open = text.find("{", array_open)
    overview_close = matching_close(text, overview_open, "{", "}")
    updated = (
        text[: overview_close + 1]
        + ",\n"
        + nav_folders()
        + "\n      "
        + text[array_close:]
    )
    path.write_text(updated, encoding="utf-8", newline="\n")
    print(f"Updated {path.relative_to(MANUAL_ROOT)}")


def main() -> None:
    library_root = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_LIBRARY
    if not library_root.is_dir():
        raise SystemExit(f"Library not found: {library_root}")
    catalog = load_library(library_root)
    pages: list[BuiltPage] = []
    locations_by_bus: dict[str, dict[tuple[str, str, str], tuple[str, str]]] = {}
    for bus in BUSES:
        built = built_pages(bus)
        for page in built:
            if page.local_ports:
                page.sections = discover_ip_family(catalog, page.bus.library)
        pages.extend(built)
        locations_by_bus[bus.library] = location_index(built)
    for page in pages:
        for name, version in page.sections:
            if (page.bus.library, name, version) not in catalog:
                raise SystemExit(f"Missing absDef {page.bus.library}:{name}:{version}")
    move_overviews()
    for page in pages:
        locations = locations_by_bus[page.bus.library]
        folder = BUS_DIR / page.bus.folder
        folder.mkdir(parents=True, exist_ok=True)
        for lang in ("ko", "en"):
            document, counts = page_html(page, lang, catalog, locations)
            suffix = ".html" if lang == "ko" else ".en.html"
            dest = folder / f"{page.stem}{suffix}"
            dest.write_text(document, encoding="utf-8", newline="\n")
            if lang == "ko":
                summary = ", ".join(f"{key}={value}" for key, value in counts.items())
                print(f"Wrote {dest.relative_to(MANUAL_ROOT)} ({summary})")
    update_index_and_parent_overview()
    update_nav()
    removed = 0
    for folder_name in ("if-pad", "if-reset", "if-clock", "if-intr"):
        for path in (BUS_DIR / folder_name).glob("absdef-ip[0-9]*"):
            path.unlink()
            removed += 1
    print(f"Removed {removed} per-index absdef_ip page(s)")


if __name__ == "__main__":
    main()
