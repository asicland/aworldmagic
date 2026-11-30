#!/usr/bin/env python3
"""Generate Korean / English sample HTML pages for the AWorldMagic user manual."""
from __future__ import annotations

import html
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asset_version import script_src

ROOT = Path(__file__).resolve().parent.parent
FOOTER_KO = "AWorldMagic User Manual · 2026-08-20"
FOOTER_EN = "AWorldMagic User Manual · 2026-08-20"


def to_en_page(out_page: str) -> str:
    if out_page.endswith(".en.html"):
        return out_page
    if out_page.endswith(".html"):
        return out_page[:-5] + ".en.html"
    return out_page + ".en.html"


def sibling_name(out_page: str, lang: str) -> str:
    name = Path(out_page).name
    if lang == "en":
        return to_en_page(name)
    return name.replace(".en.html", ".html")


def wrap(title: str, lang: str, breadcrumb: str, body: str, out_page: str) -> str:
    depth = out_page.count("/")
    base = "../" * depth if depth else ""
    ko_href = sibling_name(out_page, "ko")
    en_href = sibling_name(out_page, "en")
    footer = FOOTER_EN if lang == "en" else FOOTER_KO
    # Home already includes the product name; topic pages append the site suffix.
    doc_title = title if "AWorldMagic" in title else f"{title} — AWorldMagic"
    return f"""<!DOCTYPE html>
<html lang="{lang}">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>{html.escape(doc_title)}</title>
  <link rel="stylesheet" href="{base}assets/css/manual.css">
  <link rel="alternate" hreflang="ko" href="{html.escape(ko_href)}">
  <link rel="alternate" hreflang="en" href="{html.escape(en_href)}">
</head>
<body>
  <aside id="sidebar"></aside>
  <main>
    <nav class="breadcrumb">{breadcrumb}</nav>
    <article>
      <h1>{html.escape(title)}</h1>
      {body}
      <footer class="page-footer">{footer}</footer>
    </article>
  </main>
  <script src="{script_src(base, "nav.js")}"></script>
</body>
</html>
"""


def write_page(out_page: str, title: str, lang: str, breadcrumb: str, body: str) -> None:
    path = ROOT / out_page
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(wrap(title, lang, breadcrumb, body, out_page), encoding="utf-8", newline="\n")
    print(f"Wrote {path.relative_to(ROOT)}")


def sample_body(lang: str, page_title: str) -> str:
    if lang == "en":
        return f"""
<div class="tbd-banner"><strong>Sample page</strong> — Content will be added later.</div>
<p class="skeleton-note">This is a sample page for <strong>{html.escape(page_title)}</strong>.</p>
"""
    return f"""
<div class="tbd-banner"><strong>Sample page</strong> — 본문은 추후 작성합니다.</div>
<p class="skeleton-note">이 페이지는 <strong>{html.escape(page_title)}</strong> 샘플입니다.</p>
"""


def home_href(lang: str, depth: int) -> str:
    prefix = "../" * depth
    return prefix + ("index.en.html" if lang == "en" else "index.html")


PAGES = [
    {
        "out": "getting-started/install-app-windows.html",
        "title": {"ko": "App 설치하기 (Windows)", "en": "Install App (Windows)"},
        "section": {"ko": "시작하기", "en": "Getting Started"},
    },
    {
        "out": "getting-started/install-app-linux.html",
        "title": {"ko": "App 설치하기 (Linux)", "en": "Install App (Linux)"},
        "section": {"ko": "시작하기", "en": "Getting Started"},
    },
    {
        "out": "getting-started/quick-start.html",
        "title": {"ko": "Quick Start", "en": "Quick Start"},
        "section": {"ko": "시작하기", "en": "Getting Started"},
    },
    {
        "out": "app-guide/usage-1.html",
        "title": {"ko": "사용법1", "en": "Usage 1"},
        "section": {"ko": "앱 사용법", "en": "How to Use"},
    },
    {
        "out": "app-guide/usage-2.html",
        "title": {"ko": "사용법2", "en": "Usage 2"},
        "section": {"ko": "앱 사용법", "en": "How to Use"},
    },
    {
        "out": "app-guide/validator/abstractiondef-glib.html",
        "title": {"ko": "AbstractionDef/GLib", "en": "AbstractionDef/GLib"},
        "section": {"ko": "앱 사용법 › Validator", "en": "How to Use › Validator"},
    },
    {
        "out": "configuration/reference-1.html",
        "title": {"ko": "참조1", "en": "Reference 1"},
        "section": {"ko": "설정,참조", "en": "Settings &amp; Reference"},
    },
    {
        "out": "configuration/reference-2.html",
        "title": {"ko": "참조2", "en": "Reference 2"},
        "section": {"ko": "설정,참조", "en": "Settings &amp; Reference"},
    },
]

INDEX_KO_BODY = """
<p>AWorldMagic은 IP-XACT 라이브러리·설계 관리와 Verilog·프로젝트 워크플로를 위한 데스크톱 애플리케이션입니다.</p>
<div class="tbd-banner"><strong>Sample page</strong> — 본문은 추후 작성합니다.</div>
<p class="skeleton-note">홈 페이지 샘플입니다. 카테고리 카드와 사이드바에서 각 문서로 이동합니다.</p>

<h2>카테고리</h2>
<div class="card-grid">
  <a class="card" href="getting-started/quick-start.html">
    <h3>시작하기</h3>
    <p>설치, Quick Start, 화면 구성</p>
  </a>
  <a class="card" href="main-menu/file/save-current.html">
    <h3>메인 메뉴</h3>
    <p>File, Global Library, Project, View, Help</p>
  </a>
  <a class="card" href="trees/project-design/overview.html">
    <h3>왼쪽 트리</h3>
    <p>Project Design, Project Library, Project File, Global Library</p>
  </a>
  <a class="card" href="hw-design/canvas.html">
    <h3>HW Design</h3>
    <p>캔버스, 디자인 툴바, 탭</p>
  </a>
  <a class="card" href="component-editor/general.html">
    <h3>Component Editor</h3>
    <p>General, File sets, Parameters, Views, Ports, Bus interfaces</p>
  </a>
  <a class="card" href="right-panel/component-instance.html">
    <h3>오른쪽 패널</h3>
    <p>Instance, Ad-hoc, Interface, Connection</p>
  </a>
  <a class="card" href="designer-shell/project.html">
    <h3>아래 패널</h3>
    <p>Console, Output</p>
  </a>
  <a class="card" href="simulation/make-testbench.html">
    <h3>Simulation</h3>
    <p>TestBench, Build, Regression</p>
  </a>
  <a class="card" href="synthesis/run.html">
    <h3>Synthesis</h3>
    <p>Verilog List, SDC, Run, Break</p>
  </a>
  <a class="card" href="app-guide/validator/double-click.html">
    <h3>검증</h3>
    <p>Double Click, AbstractionDef/GLib, PortMap/ProjectLib</p>
  </a>
  <a class="card" href="ip-xact/qa.html">
    <h3>IP-XACT</h3>
    <p>Q&amp;A</p>
  </a>
  <a class="card" href="release-note/v1.4.0.8.html">
    <h3>릴리스 노트</h3>
    <p>v1.4.0.8, v1.4.0.5</p>
  </a>
</div>
"""

INDEX_EN_BODY = """
<p>AWorldMagic is a desktop application for IP-XACT library and design management, plus Verilog and project workflows.</p>
<div class="tbd-banner"><strong>Sample page</strong> — Content will be added later.</div>
<p class="skeleton-note">This is a sample home page. Use the category cards or the sidebar to open each topic.</p>

<h2>Categories</h2>
<div class="card-grid">
  <a class="card" href="getting-started/quick-start.en.html">
    <h3>Getting Started</h3>
    <p>Install, Quick Start, Window Layout</p>
  </a>
  <a class="card" href="main-menu/file/save-current.en.html">
    <h3>Main Menu</h3>
    <p>File, Global Library, Project, View, Help</p>
  </a>
  <a class="card" href="trees/project-design/overview.en.html">
    <h3>Left Trees</h3>
    <p>Project Design, Project Library, Project File, Global Library</p>
  </a>
  <a class="card" href="hw-design/canvas.en.html">
    <h3>HW Design</h3>
    <p>Canvas, design toolbar, tabs</p>
  </a>
  <a class="card" href="component-editor/general.en.html">
    <h3>Component Editor</h3>
    <p>General, File sets, Parameters, Views, Ports, Bus interfaces</p>
  </a>
  <a class="card" href="right-panel/component-instance.en.html">
    <h3>Right Panel</h3>
    <p>Instance, Ad-hoc, Interface, Connection</p>
  </a>
  <a class="card" href="designer-shell/project.en.html">
    <h3>Bottom Panel</h3>
    <p>Console, Output</p>
  </a>
  <a class="card" href="simulation/make-testbench.en.html">
    <h3>Simulation</h3>
    <p>TestBench, Build, Regression</p>
  </a>
  <a class="card" href="synthesis/run.en.html">
    <h3>Synthesis</h3>
    <p>Verilog List, SDC, Run, Break</p>
  </a>
  <a class="card" href="app-guide/validator/double-click.en.html">
    <h3>Validation</h3>
    <p>Double Click, AbstractionDef/GLib, PortMap/ProjectLib</p>
  </a>
  <a class="card" href="ip-xact/qa.en.html">
    <h3>IP-XACT</h3>
    <p>Q&amp;A</p>
  </a>
  <a class="card" href="release-note/v1.4.0.8.en.html">
    <h3>Release Note</h3>
    <p>v1.4.0.8, v1.4.0.5</p>
  </a>
</div>
"""


def main() -> None:
    write_page(
        "index.html",
        "AWorldMagic — User Manual",
        "ko",
        '<a href="index.html">Home</a>',
        INDEX_KO_BODY,
    )
    write_page(
        "index.en.html",
        "AWorldMagic — User Manual",
        "en",
        '<a href="index.en.html">Home</a>',
        INDEX_EN_BODY,
    )

    for page in PAGES:
        out_ko = page["out"]
        out_en = to_en_page(out_ko)
        depth = out_ko.count("/")
        for lang, out in (("ko", out_ko), ("en", out_en)):
            title = page["title"][lang]
            home = home_href(lang, depth)
            home_label = "Home"
            section = page["section"][lang]
            breadcrumb = f'<a href="{home}">{home_label}</a> &rsaquo; {section}'
            write_page(out, title, lang, breadcrumb, sample_body(lang, title))


if __name__ == "__main__":
    main()
