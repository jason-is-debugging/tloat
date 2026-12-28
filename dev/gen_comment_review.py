#!/usr/bin/env python3
"""Generate docs/review/comments.html: a zero-duplicate Doxygen comment sheet.

Scans every public header under include/ recursively, extracts each Doxygen
/** ... */ block once, and renders a single-page review document with sidebar
index, search filter, source location, comment text and following declaration.

Stdlib only; no third-party dependencies.
"""

from __future__ import annotations

import html
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INCLUDE = ROOT / "include"
OUTPUT = ROOT / "docs" / "review" / "comments.html"

BLOCK_START = re.compile(r"^\s*/\*\*")

CSS = """
:root {
  --bg: #ffffff;
  --side: #f6f8fa;
  --border: #e1e4e8;
  --text: #24292f;
  --muted: #57606a;
  --accent: #0969da;
  --code: #f6f8fa;
  --mark: #fff8c5;
}
* { box-sizing: border-box; }
body {
  margin: 0;
  background: var(--bg);
  color: var(--text);
  font: 14px/1.55 -apple-system, BlinkMacSystemFont, "Segoe UI", "Noto Sans CJK SC", sans-serif;
}
#layout { display: flex; min-height: 100vh; }
#sidebar {
  width: 310px;
  flex: 0 0 310px;
  background: var(--side);
  border-right: 1px solid var(--border);
  position: sticky;
  top: 0;
  height: 100vh;
  overflow-y: auto;
  padding: 16px 12px 28px;
}
#sidebar h1 { font-size: 16px; margin: 0 0 4px; }
#sidebar .sub { color: var(--muted); font-size: 12px; margin: 0 0 12px; }
#filter {
  width: 100%;
  padding: 7px 9px;
  border: 1px solid var(--border);
  border-radius: 6px;
  background: #fff;
  color: var(--text);
  font: inherit;
  margin-bottom: 6px;
}
#status { color: var(--muted); font-size: 12px; margin: 0 0 12px; }
ul { list-style: none; margin: 0; padding: 0; }
.file-group { margin-bottom: 10px; }
.file-link {
  display: inline-block;
  font-weight: 600;
  color: var(--text);
  text-decoration: none;
  word-break: break-all;
}
.file-link:hover { color: var(--accent); }
.file-count {
  float: right;
  font-size: 11px;
  color: var(--muted);
  background: #eaeef2;
  border-radius: 9px;
  padding: 0 6px;
}
.block-links { padding-left: 10px; margin-top: 3px; }
.block-links a {
  display: block;
  color: var(--muted);
  text-decoration: none;
  font: 12px/1.6 ui-monospace, SFMono-Regular, Consolas, monospace;
  padding: 1px 4px;
  border-radius: 3px;
}
.block-links a:hover, .block-links a.active { color: var(--accent); background: #ddf4ff; }
#content { flex: 1; min-width: 0; padding: 20px 32px 64px; max-width: 1080px; }
.page-head {
  border-bottom: 1px solid var(--border);
  padding-bottom: 12px;
  margin-bottom: 20px;
}
.page-head h1 { font-size: 22px; margin: 0 0 6px; }
.page-head p { color: var(--muted); margin: 0; }
.file-section { margin-bottom: 34px; }
.file-section h2 {
  font-size: 16px;
  border-bottom: 1px solid var(--border);
  padding-bottom: 6px;
  margin: 0 0 14px;
  font-family: ui-monospace, SFMono-Regular, Consolas, monospace;
}
.file-meta { color: var(--muted); font-size: 12px; font-weight: normal; }
.block {
  border: 1px solid var(--border);
  border-radius: 6px;
  margin-bottom: 12px;
  padding: 10px 14px;
  background: #fff;
}
.block h3 { margin: 0 0 8px; font-size: 13px; font-weight: 600; }
.block h3 a {
  color: var(--accent);
  text-decoration: none;
  font-family: ui-monospace, SFMono-Regular, Consolas, monospace;
}
.comment {
  font: 13px/1.55 ui-monospace, SFMono-Regular, Consolas, "Noto Sans Mono CJK SC", monospace;
  white-space: pre-wrap;
  word-break: break-word;
}
.cline { min-height: 1.55em; }
.signature {
  margin-top: 8px;
  padding-top: 6px;
  border-top: 1px dashed var(--border);
  color: var(--muted);
  font: 12px/1.45 ui-monospace, SFMono-Regular, Consolas, monospace;
  word-break: break-word;
}
.hidden { display: none !important; }
mark { background: var(--mark); color: inherit; }
@media (max-width: 860px) {
  #layout { display: block; }
  #sidebar { position: static; width: auto; height: auto; border-right: none; border-bottom: 1px solid var(--border); }
  #content { padding: 16px; }
}
""".strip()

JS = """
(function () {
  var filter = document.getElementById('filter');
  var status = document.getElementById('status');
  var links = Array.prototype.slice.call(document.querySelectorAll('[data-search]'));
  var blocks = Array.prototype.slice.call(document.querySelectorAll('.block'));
  var sections = Array.prototype.slice.call(document.querySelectorAll('.file-section'));
  var total = blocks.length;
  var fileSections = Array.prototype.slice.call(document.querySelectorAll('.file-section'));
  var fileGroups = Array.prototype.slice.call(document.querySelectorAll('#index .file-group'));
  function groupFor(section) {
    for (var i = 0; i < fileGroups.length; i++) {
      if (fileGroups[i].querySelector('.file-link').getAttribute('href') === '#' + section.id) {
        return fileGroups[i];
      }
    }
    return null;
  }
  function apply() {
    var q = filter.value.trim().toLowerCase();
    var shown = 0;
    blocks.forEach(function (block) {
      var hit = !q || (block.getAttribute('data-search') + ' ' +
        block.querySelector('h3').textContent).toLowerCase().indexOf(q) !== -1;
      block.classList.toggle('hidden', !hit);
      if (hit) shown++;
    });
    links.forEach(function (link) {
      var hit = !q || (link.getAttribute('data-search') + ' ' +
        link.textContent).toLowerCase().indexOf(q) !== -1;
      link.classList.toggle('hidden', !hit);
    });
    fileSections.forEach(function (sec) {
      var visible = sec.querySelectorAll('.block:not(.hidden)').length;
      sec.classList.toggle('hidden', visible === 0);
      var group = groupFor(sec);
      if (group) group.classList.toggle('hidden', visible === 0);
    });
    document.querySelectorAll('.block-links').forEach(function (ul) {
      ul.classList.toggle('hidden', ul.querySelectorAll('li:not(.hidden)').length === 0);
    });
    status.textContent = 'Showing ' + shown + ' / ' + total + ' blocks';
  }
  filter.addEventListener('input', apply);
})();
""".strip()


def extract_blocks(lines: list[str]) -> list[tuple[int, list[str], str]]:
    """Return (1-based start line, comment lines, following declaration)."""
    blocks: list[tuple[int, list[str], str]] = []
    i = 0
    while i < len(lines):
        if not BLOCK_START.match(lines[i]):
            i += 1
            continue
        start = i
        while i < len(lines) and "*/" not in lines[i]:
            i += 1
        if i == len(lines):
            break
        comment = lines[start : i + 1]
        j = i + 1
        while j < len(lines) and not lines[j].strip():
            j += 1
        signature = lines[j].strip() if j < len(lines) else ""
        blocks.append((start + 1, comment, signature))
        i += 1
    return blocks


def main() -> None:
    files = sorted(INCLUDE.rglob("*.h"))
    all_files: list[tuple[str, list[tuple[int, list[str], str]]]] = []
    for path in files:
        rel = path.relative_to(ROOT).as_posix()
        lines = path.read_text(encoding="utf-8").splitlines()
        blocks = extract_blocks(lines)
        if blocks:
            all_files.append((rel, blocks))

    total = sum(len(blocks) for _, blocks in all_files)
    index: list[str] = []
    sections: list[str] = []
    fid = 0
    for rel, blocks in all_files:
        fid += 1
        links: list[str] = []
        articles: list[str] = []
        for bid, (lineno, comment, signature) in enumerate(blocks, 1):
            bid_str = f"file-{fid}-b{bid}"
            anchor = f"{rel}:{lineno}"
            search = html.escape(" ".join(line.strip() for line in comment), quote=True)
            links.append(
                f'<li><a href="#{bid_str}" data-search="{search}">'
                f"{html.escape(anchor)}</a></li>"
            )
            clines = "\n".join(
                f'<div class="cline">{html.escape(line)}</div>' for line in comment
            )
            articles.append(
                f'<article class="block" id="{bid_str}" data-search="{search}">'
                f'<h3><a href="#{bid_str}">{html.escape(anchor)}</a></h3>\n'
                f'<div class="comment">\n{clines}\n</div>\n'
                f'<div class="signature" title="following declaration">'
                f"{html.escape(signature)}</div>\n"
                f"</article>"
            )
        index.append(
            f'<li class="file-group"><a class="file-link" href="#file-{fid}">'
            f"{html.escape(rel)}</a>"
            f'<span class="file-count">{len(blocks)}</span>'
            f'<ul class="block-links">\n' + "\n".join(links) + "\n</ul></li>"
        )
        sections.append(
            f'<section class="file-section" id="file-{fid}">'
            f"<h2>{html.escape(rel)} "
            f'<span class="file-meta">{len(blocks)} blocks</span></h2>\n'
            + "\n".join(articles)
            + "\n</section>"
        )

    doc = (
        "<!DOCTYPE html>\n"
        '<html lang="zh-CN">\n'
        "<head>\n"
        '<meta charset="utf-8">\n'
        '<meta name="viewport" content="width=device-width, initial-scale=1">\n'
        "<title>Tloat Comment Review - zero-duplicate sheet</title>\n"
        "<style>\n" + CSS + "\n</style>\n"
        "</head>\n"
        "<body>\n"
        '<div id="layout">\n'
        '<nav id="sidebar" aria-label="Header index">\n'
        "  <h1>Tloat Comment Review</h1>\n"
        f'  <p class="sub">{len(all_files)} headers &middot; {total} comment blocks '
        "(each appears once)</p>\n"
        '  <input id="filter" type="search" placeholder="Filter tags / keywords / file:line" autocomplete="off">\n'
        f'  <p id="status">Showing {total} / {total} blocks</p>\n'
        '  <ul id="index">\n' + "\n".join(index) + "\n  </ul>\n"
        "</nav>\n"
        '<main id="content">\n'
        '<div class="page-head">\n'
        "  <h1>Tloat Comment Review</h1>\n"
        "  <p>Every Doxygen comment block in public headers appears exactly once; "
        "filter to review tags and declarations.</p>\n"
        "</div>\n" + "\n".join(sections) + "\n</main>\n"
        "</div>\n"
        "<script>\n" + JS + "\n</script>\n"
        "</body>\n"
        "</html>\n"
    )

    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT.write_text(doc, encoding="utf-8")
    print(f"Generated {OUTPUT.relative_to(ROOT)}: {len(all_files)} headers, "
          f"{total} comment blocks")


if __name__ == "__main__":
    main()
