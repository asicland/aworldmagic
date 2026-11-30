#!/usr/bin/env python3
"""Embed nav.json into assets/js/nav.js for file:// local browsing (no fetch)."""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NAV_JSON = ROOT / "nav.json"
NAV_JS = ROOT / "assets" / "js" / "nav.js"

NAV_JS_HEADER = """/**
 * Sidebar navigation loader for AWorldMagic Develop Manual (Korean only).
 * MANUAL_NAV is embedded from nav.json (file:// safe — no fetch required).
 * After editing nav.json, run: py -3 doc/www/develop-manual/aworldmagic/_bootstrap/sync_nav_to_js.py
 */
(function () {
  'use strict';

"""

NAV_JS_FOOTER = """
  function pickTitle(node) {
    if (!node) return '';
    var t = node.title;
    if (t && typeof t === 'object') {
      return t.ko || t.en || '';
    }
    return t || '';
  }

  function getBasePath() {
    var script = document.currentScript;
    if (!script || !script.src) {
      var scripts = document.getElementsByTagName('script');
      for (var i = scripts.length - 1; i >= 0; i--) {
        if (scripts[i].src && scripts[i].src.indexOf('nav.js') !== -1) {
          script = scripts[i];
          break;
        }
      }
    }
    if (!script || !script.src) {
      return '';
    }

    var scriptPath = new URL(script.src).pathname.replace(/\\\\/g, '/');
    var manualSegments = scriptPath.replace(/\\/assets\\/js\\/nav\\.js$/i, '')
      .split('/').filter(Boolean);

    var pagePath = window.location.pathname.replace(/\\\\/g, '/');
    var pageDir = pagePath.substring(0, pagePath.lastIndexOf('/') + 1);
    var pageSegments = pageDir.split('/').filter(Boolean);

    var common = 0;
    while (common < manualSegments.length && common < pageSegments.length
        && manualSegments[common] === pageSegments[common]) {
      common++;
    }

    var ups = pageSegments.length - common;
    var downs = manualSegments.slice(common);
    return (ups > 0 ? '../'.repeat(ups) : '') + (downs.length ? downs.join('/') + '/' : '');
  }

  function normalizeHref(href) {
    try {
      var base = window.location.href;
      return new URL(href, base).pathname.replace(/\\\\/g, '/');
    } catch (e) {
      return href;
    }
  }

  function isActive(href) {
    var current = window.location.pathname.replace(/\\\\/g, '/').split('/').filter(Boolean);
    var target = normalizeHref(href).split('/').filter(Boolean);
    if (!current.length || !target.length) return false;
    var n = Math.min(current.length, target.length, 3);
    for (var i = 1; i <= n; i++) {
      if (current[current.length - i] !== target[target.length - i]) return false;
    }
    return true;
  }

  function renderLink(item, base, depth) {
    var a = document.createElement('a');
    a.className = 'nav-link';
    if (depth) {
      a.classList.add('nav-link-depth-' + depth);
    }
    var href = item.href || '';
    a.href = base + href;
    a.textContent = pickTitle(item);
    if (item.status === 'tbd' || item.status === 'skeleton' || item.status === 'sample') {
      a.classList.add('sample');
    }
    if (isActive(base + href)) a.classList.add('active');
    return a;
  }

  function containsActive(node) {
    return !!(node && node.querySelector && node.querySelector('a.nav-link.active'));
  }

  function renderNavNodes(nodes, base, depth) {
    var frag = document.createDocumentFragment();
    (nodes || []).forEach(function (node) {
      if (node.children) {
        var group = document.createElement('details');
        group.className = 'nav-group';
        group.setAttribute('data-depth', String(depth));
        var gt = document.createElement('summary');
        gt.className = 'nav-group-title';
        gt.textContent = pickTitle(node);
        var kids = renderNavNodes(node.children, base, depth + 1);
        group.open = containsActive(kids);
        group.appendChild(gt);
        group.appendChild(kids);
        frag.appendChild(group);
      } else {
        frag.appendChild(renderLink(node, base, depth));
      }
    });
    return frag;
  }

  function renderSection(section, base) {
    var details = document.createElement('details');
    details.className = 'nav-section';
    var title = document.createElement('summary');
    title.className = 'nav-section-title';
    title.textContent = pickTitle(section);
    var kids = renderNavNodes(section.children || [], base, 1);
    details.open = containsActive(kids);
    details.appendChild(title);
    details.appendChild(kids);
    return details;
  }

  function renderNav(sidebar, nav, base) {
    sidebar.innerHTML = '';
    var title = document.createElement('div');
    title.className = 'sidebar-title';
    var home = document.createElement('a');
    home.href = base + (nav.home || 'index.html');
    home.textContent = pickTitle(nav) || 'Manual';
    title.appendChild(home);
    sidebar.appendChild(title);

    (nav.sections || []).forEach(function (section) {
      sidebar.appendChild(renderSection(section, base));
    });
  }

  function init() {
    var sidebar = document.getElementById('sidebar');
    if (!sidebar) return;

    var base = getBasePath();
    renderNav(sidebar, MANUAL_NAV, base);
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }
})();
"""


def main() -> None:
    nav = json.loads(NAV_JSON.read_text(encoding="utf-8"))
    nav_literal = json.dumps(nav, ensure_ascii=False, indent=2)
    content = NAV_JS_HEADER + "  var MANUAL_NAV = " + nav_literal + ";\n" + NAV_JS_FOOTER
    NAV_JS.parent.mkdir(parents=True, exist_ok=True)
    NAV_JS.write_text(content, encoding="utf-8", newline="\n")
    print(f"Wrote {NAV_JS}")

    from patch_js_script_tags import patch_all_html

    changed = patch_all_html()
    if changed:
        print(f"Patched {len(changed)} HTML file(s) with script ?v= tags.")


if __name__ == "__main__":
    main()
