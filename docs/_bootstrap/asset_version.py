"""Single source for manual JS cache-bust query (?v=). Bump when deploying nav JS."""
from __future__ import annotations

MANUAL_JS_VERSION = "2026120403"


def script_src(base: str, name: str) -> str:
    return f"{base}assets/js/{name}?v={MANUAL_JS_VERSION}"
