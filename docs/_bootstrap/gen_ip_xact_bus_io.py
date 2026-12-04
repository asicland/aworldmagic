#!/usr/bin/env python3
"""Generate global-library/ip-xact-bus-io.html (+ .en.html) from asicland if_* XMLs."""
from __future__ import annotations

from collections import OrderedDict
from html import escape
from pathlib import Path
import xml.etree.ElementTree as ET

LIB_ROOT = Path(r"C:\AsicLand\github\awm-prj\awm_prj_riscv_verilator_model\rvm_awm\library\asicland")
OUT_DIR = Path(__file__).resolve().parent.parent / "global-library"
ORDER = [
    "if_ahb",
    "if_apb",
    "if_clock",
    "if_event",
    "if_hw_reset",
    "if_intr",
    "if_pad",
    "if_reset",
    "if_signal",
    "if_top",
    "if_wire",
    "if_xclk",
    "if_xrst",
]


def local_name(tag: str) -> str:
    return tag.split("}", 1)[-1] if "}" in tag else tag


def el_text(el: ET.Element | None) -> str:
    return (el.text or "").strip() if el is not None else ""


def read_doc(xml_path: Path) -> tuple[str, str, str, str, str] | None:
    root = ET.parse(xml_path).getroot()
    vals: dict[str, str] = {}
    description = ""
    for child in list(root):
        ln = local_name(child.tag)
        if ln in ("vendor", "library", "name", "version") and ln not in vals:
            vals[ln] = el_text(child)
        elif ln == "description" and not description:
            description = " ".join(el_text(child).split())
    if len(vals) < 4:
        return None
    return vals["vendor"], vals["library"], vals["name"], vals["version"], description


def collect_groups() -> OrderedDict[str, list[tuple[str, str]]]:
    groups: OrderedDict[str, list[tuple[str, str]]] = OrderedDict()
    for lib_name in ORDER:
        lib_dir = LIB_ROOT / lib_name
        if not lib_dir.is_dir():
            continue
        seen: OrderedDict[str, str] = OrderedDict()
        for xml in sorted(lib_dir.rglob("*.xml")):
            parsed = read_doc(xml)
            if not parsed:
                continue
            vendor, library, name, version, description = parsed
            vlnv = f"{vendor}:{library}:{name}:{version}"
            if vlnv not in seen:
                seen[vlnv] = description
        groups[lib_name] = list(seen.items())
    return groups


def render_rows(groups: OrderedDict[str, list[tuple[str, str]]]) -> str:
    lines: list[str] = []
    for idx, (_lib_name, items) in enumerate(groups.items()):
        if not items:
            continue
        parity = "even" if idx % 2 == 0 else "odd"
        row_class = f"vendor-if-{parity}"
        for vlnv, description in items:
            lines.append(f'          <tr class="{row_class}">')
            lines.append(f"            <td><code>{escape(vlnv)}</code></td>")
            lines.append(f"            <td>{escape(description)}</td>")
            lines.append("          </tr>")
    return "\n".join(lines)


def page(lang: str, rows: str) -> str:
    if lang == "ko":
        home = "../index.html"
        href_ko = "ip-xact-bus-io.html"
        href_en = "ip-xact-bus-io.en.html"
        intro = """      <p>
        GitHub 배포판 Global Library의 IP-XACT Bus는 Asicland에서 작성한 <strong>Bus Definition</strong>과 <strong>Abstraction Definition</strong>만 포함합니다.
        타사 버스 정의는 이 목록에 들어 있지 않습니다.
      </p>
      <p>
        asicland 라이브러리의 IP-XACT Bus(IO) 목록입니다.
      </p>
      <p>
        Asicland Bus Model에 대한 설명은
        <a href="../asicland-bus-model/overview.html">Asicland Bus Model — Overview</a>를 참고하세요.
      </p>"""
        title = "IP-XACT Bus(IO) — Global_Library — AWorldMagic"
        h1 = "IP-XACT Bus(IO)"
        html_lang = "ko"
    else:
        home = "../index.en.html"
        href_ko = "ip-xact-bus-io.html"
        href_en = "ip-xact-bus-io.en.html"
        intro = """      <p>
        The following applies only to the <strong>GitHub release</strong>.
        In the GitHub Global Library, IP-XACT buses include only <strong>Bus Definitions</strong> and <strong>Abstraction Definitions</strong> written by Asicland.
        Third-party bus definitions are not in this list.
        An internal release of the Global Library may differ.
      </p>
      <p>
        IP-XACT Bus/IO list from the asicland library.
        For the role of the Global Library, see <a href="overview.en.html">Overview</a>.
        For Component (IP) entries, see <a href="ip-xact-component.en.html">IP-XACT Component (IP)</a>.
      </p>
      <p>
        For the Asicland Bus Model, see
        <a href="../asicland-bus-model/overview.en.html">Asicland Bus Model — Overview</a>.
      </p>"""
        title = "IP-XACT Bus(IO) — Global_Library — AWorldMagic"
        h1 = "IP-XACT Bus(IO)"
        html_lang = "en"

    return f"""<!DOCTYPE html>
<html lang="{html_lang}">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>{title}</title>
  <link rel="stylesheet" href="../assets/css/manual.css">
  <link rel="alternate" hreflang="ko" href="{href_ko}">
  <link rel="alternate" hreflang="en" href="{href_en}">
</head>
<body>
  <aside id="sidebar"></aside>
  <main>
    <nav class="breadcrumb"><a href="{home}">Home</a> &rsaquo; Global_Library &rsaquo; IP-XACT Bus(IO)</nav>
    <article>
      <h1>{h1}</h1>

{intro}

      <table>
        <thead>
          <tr>
            <th>VLNV</th>
            <th>Desc</th>
          </tr>
        </thead>
        <tbody>
{rows}
        </tbody>
      </table>

      <footer class="page-footer">AWorldMagic User Manual · 2026-12-04</footer>
    </article>
  </main>
  <script src="../assets/js/nav.js?v=2026120403"></script>
</body>
</html>
"""


def main() -> None:
    groups = collect_groups()
    total = sum(len(v) for v in groups.values())
    print("groups:", {k: len(v) for k, v in groups.items()})
    print("TOTAL", total)
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    rows = render_rows(groups)
    (OUT_DIR / "ip-xact-bus-io.html").write_text(
        page("ko", rows), encoding="utf-8", newline="\n"
    )
    (OUT_DIR / "ip-xact-bus-io.en.html").write_text(
        page("en", rows), encoding="utf-8", newline="\n"
    )
    print("Wrote", OUT_DIR / "ip-xact-bus-io.html")
    print("Wrote", OUT_DIR / "ip-xact-bus-io.en.html")


if __name__ == "__main__":
    main()
