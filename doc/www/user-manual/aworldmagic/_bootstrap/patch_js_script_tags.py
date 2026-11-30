#!/usr/bin/env python3
"""Patch all manual HTML files to use ?v= on nav.js."""
from __future__ import annotations

import re
import sys
from pathlib import Path

from asset_version import MANUAL_JS_VERSION

ROOT = Path(__file__).resolve().parent.parent

_SCRIPT_PATTERN = re.compile(
    r'((?:\.\./)*)assets/js/(nav)\.js(?:\?v=[^"]*)?"'
)


def _repl(match: re.Match[str]) -> str:
    prefix = match.group(1)
    name = match.group(2)
    return f'{prefix}assets/js/{name}.js?v={MANUAL_JS_VERSION}"'


def patch_html(path: Path) -> bool:
    text = path.read_text(encoding="utf-8")
    updated = _SCRIPT_PATTERN.sub(_repl, text)
    if updated == text:
        return False
    path.write_text(updated, encoding="utf-8", newline="\n")
    return True


def patch_all_html() -> list[Path]:
    changed: list[Path] = []
    for html_path in sorted(ROOT.rglob("*.html")):
        if "_bootstrap" in html_path.parts:
            continue
        if patch_html(html_path):
            changed.append(html_path)
    return changed


def main() -> int:
    changed = patch_all_html()
    if not changed:
        print(f"No HTML changes (already at v={MANUAL_JS_VERSION}).")
        return 0
    print(f"Patched {len(changed)} HTML file(s) with ?v={MANUAL_JS_VERSION}:")
    for path in changed:
        print(f"  {path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
