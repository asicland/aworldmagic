#!/usr/bin/env python3
"""Embed nav.json into assets/js/nav.js for file:// local browsing (no fetch)."""
from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NAV_JSON = ROOT / "nav.json"
NAV_JS = ROOT / "assets" / "js" / "nav.js"

NAV_JS_HEADER = """/**
 * Sidebar navigation loader for AWorldMagic User Manual.
 * MANUAL_NAV is embedded from nav.json (file:// safe — no fetch required).
 * After editing nav.json, run: py -3 doc/www/user-manual/aworldmagic/_bootstrap/sync_nav_to_js.py
 */
(function () {
  'use strict';

"""

NAV_JS_FOOTER = """
  function currentFileName() {
    var path = window.location.pathname.replace(/\\\\/g, '/');
    var name = path.substring(path.lastIndexOf('/') + 1);
    return name || 'index.html';
  }

  function currentLang() {
    return /\\.en\\.html$/i.test(currentFileName()) ? 'en' : 'ko';
  }

  function pickTitle(node, lang) {
    if (!node) return '';
    var t = node.title;
    if (t && typeof t === 'object') {
      return t[lang] || t.ko || t.en || '';
    }
    return t || '';
  }

  function splitHref(href) {
    var hash = '';
    var query = '';
    var i = href.indexOf('#');
    if (i >= 0) {
      hash = href.substring(i);
      href = href.substring(0, i);
    }
    var j = href.indexOf('?');
    if (j >= 0) {
      query = href.substring(j);
      href = href.substring(0, j);
    }
    return { path: href, query: query, hash: hash };
  }

  function toLangHref(href, lang) {
    var parts = splitHref(href || '');
    var stripped = parts.path.replace(/\\.en\\.html$/i, '.html');
    var next = lang === 'en'
      ? stripped.replace(/\\.html$/i, '.en.html')
      : stripped;
    return next + parts.query + parts.hash;
  }

  function siblingPageHref(lang) {
    return toLangHref(currentFileName(), lang);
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

  function renderLink(item, base, lang, depth) {
    var a = document.createElement('a');
    a.className = 'nav-link';
    if (depth) {
      a.classList.add('nav-link-depth-' + depth);
    }
    var href = toLangHref(item.href, lang);
    a.href = base + href;
    a.textContent = pickTitle(item, lang);
    if (item.status === 'tbd' || item.status === 'skeleton' || item.status === 'sample') {
      a.classList.add('sample');
    }
    if (isActive(base + href)) a.classList.add('active');
    return a;
  }

  function containsActive(node) {
    return !!(node && node.querySelector && node.querySelector('a.nav-link.active'));
  }

  function renderNavNodes(nodes, base, lang, depth) {
    var frag = document.createDocumentFragment();
    (nodes || []).forEach(function (node) {
      if (node.children) {
        var group = document.createElement('details');
        group.className = 'nav-group';
        group.setAttribute('data-depth', String(depth));
        var gt = document.createElement('summary');
        gt.className = 'nav-group-title';
        gt.textContent = pickTitle(node, lang);
        var kids = renderNavNodes(node.children, base, lang, depth + 1);
        group.open = containsActive(kids);
        group.appendChild(gt);
        group.appendChild(kids);
        frag.appendChild(group);
      } else {
        frag.appendChild(renderLink(node, base, lang, depth));
      }
    });
    return frag;
  }

  function renderSection(section, base, lang) {
    var details = document.createElement('details');
    details.className = 'nav-section';
    var title = document.createElement('summary');
    title.className = 'nav-section-title';
    title.textContent = pickTitle(section, lang);
    var kids = renderNavNodes(section.children || [], base, lang, 1);
    details.open = containsActive(kids);
    details.appendChild(title);
    details.appendChild(kids);
    return details;
  }

  function renderLangSwitch(lang) {
    var wrap = document.createElement('div');
    wrap.className = 'lang-switch';
    ['ko', 'en'].forEach(function (code) {
      var a = document.createElement('a');
      a.href = siblingPageHref(code);
      a.textContent = code === 'ko' ? 'KO' : 'EN';
      a.setAttribute('hreflang', code);
      if (code === lang) a.classList.add('active');
      wrap.appendChild(a);
    });
    return wrap;
  }

  function renderNav(sidebar, nav, base, lang) {
    sidebar.innerHTML = '';
    var title = document.createElement('div');
    title.className = 'sidebar-title';
    var home = document.createElement('a');
    home.href = base + toLangHref(nav.home || 'index.html', lang);
    home.textContent = pickTitle(nav, lang) || 'Manual';
    title.appendChild(home);
    sidebar.appendChild(title);
    sidebar.appendChild(renderLangSwitch(lang));

    (nav.sections || []).forEach(function (section) {
      sidebar.appendChild(renderSection(section, base, lang));
    });
  }

  function init() {
    var sidebar = document.getElementById('sidebar');
    if (!sidebar) return;

    var base = getBasePath();
    renderNav(sidebar, MANUAL_NAV, base, currentLang());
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
