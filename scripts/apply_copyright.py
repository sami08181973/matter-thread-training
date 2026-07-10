#!/usr/bin/env python3
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================
"""Apply copyright headers and HTML watermarks across the training codebase."""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

COMPANY = "Embedded AI Design labs Pvt Ltd"
AUTHOR = "Muhammad Samiullah (CTO)"
YEAR = "2026"

C_COPYRIGHT = f""" * @copyright Copyright (c) {YEAR} {COMPANY}. All rights reserved.
 * @author    {AUTHOR}, {COMPANY}"""

PYTHON_HDR = f'''# =============================================================================
# Copyright (c) {YEAR} {COMPANY}. All rights reserved.
# Author: {AUTHOR}, {COMPANY}
# Unauthorized copying, distribution, or modification is strictly prohibited.
# =============================================================================

'''

GO_HDR = f"""// =============================================================================
// Copyright (c) {YEAR} {COMPANY}. All rights reserved.
// Author: {AUTHOR}, {COMPANY}
// Unauthorized copying, distribution, or modification is strictly prohibited.
// =============================================================================

"""

HASH_HDR = f"""# =============================================================================
# Copyright (c) {YEAR} {COMPANY}. All rights reserved.
# Author: {AUTHOR}, {COMPANY}
# =============================================================================

"""

XML_HDR = f"""<!--
  Copyright (c) {YEAR} {COMPANY}. All rights reserved.
  Author: {AUTHOR}, {COMPANY}
-->

"""

SKIP_DIRS = {".git", "build", "__pycache__", "target", ".terraform"}


def has_copyright(text: str) -> bool:
    return "Embedded AI Design labs" in text


def patch_c_file(content: str) -> str:
    if has_copyright(content):
        return content
    if content.startswith("/**"):
        return content.replace(" */", f"\n{C_COPYRIGHT}\n */", 1)
    return f"""/**
 * @copyright Copyright (c) {YEAR} {COMPANY}. All rights reserved.
 * @author    {AUTHOR}, {COMPANY}
 */

""" + content


def patch_py(content: str) -> str:
    if has_copyright(content):
        return content
    if content.startswith("#!"):
        lines = content.split("\n", 1)
        return lines[0] + "\n" + PYTHON_HDR + (lines[1] if len(lines) > 1 else "")
    return PYTHON_HDR + content


def patch_go(content: str) -> str:
    if has_copyright(content):
        return content
    return GO_HDR + content


def patch_hash(content: str) -> str:
    if has_copyright(content):
        return content
    if content.startswith("#!"):
        lines = content.split("\n", 1)
        return lines[0] + "\n" + HASH_HDR + (lines[1] if len(lines) > 1 else "")
    return HASH_HDR + content


def patch_java(content: str) -> str:
    if has_copyright(content):
        return content
    hdr = f"""/**
 * @copyright Copyright (c) {YEAR} {COMPANY}. All rights reserved.
 * @author    {AUTHOR}, {COMPANY}
 */

"""
    if content.startswith("package "):
        return hdr + content
    return hdr + content


def patch_xml(content: str) -> str:
    if has_copyright(content):
        return content
    if content.startswith("<?xml"):
        idx = content.find("?>") + 2
        return content[:idx] + "\n" + XML_HDR + content[idx:]
    return XML_HDR + content


def patch_md(content: str) -> str:
    if has_copyright(content):
        return content
    hdr = f"""<!--
Copyright (c) {YEAR} {COMPANY}. All rights reserved.
Author: {AUTHOR}, {COMPANY}
-->

"""
    return hdr + content


def patch_html(content: str) -> str:
    if "copyright-watermark" in content:
        return content

    meta = f'''  <meta name="author" content="{AUTHOR}, {COMPANY}">
  <meta name="copyright" content="Copyright (c) {YEAR} {COMPANY}">'''

    if "<head>" in content and 'name="author"' not in content:
        content = content.replace("<head>", "<head>\n" + meta, 1)

    watermark = '\n  <div class="copyright-watermark" aria-hidden="true">Embedded AI Design labs Pvt Ltd</div>'
    if "<body>" in content and "copyright-watermark" not in content:
        content = content.replace("<body>", "<body>" + watermark, 1)

    footer_block = f"""      <p class="copyright-notice">&copy; {YEAR} {COMPANY}. All rights reserved.</p>
      <p class="author-notice">Author: {AUTHOR}</p>"""

    if "site-footer" in content and "copyright-notice" not in content:
        content = re.sub(
            r"(<footer class=\"site-footer\">[\s\S]*?<div class=\"container\">)",
            r"\1\n" + footer_block,
            content,
            count=1,
        )
    elif "</body>" in content and "copyright-notice" not in content:
        mini = f"""
  <footer class="site-footer"><div class="container">
{footer_block}
  </div></footer>"""
        content = content.replace("</body>", mini + "\n</body>")

    html_comment = f"""<!--
  Copyright (c) {YEAR} {COMPANY}. All rights reserved.
  Author: {AUTHOR}, {COMPANY}
-->
"""
    if not content.startswith("<!--"):
        content = html_comment + content

    return content


def patch_css(content: str) -> str:
    if has_copyright(content):
        if "copyright-watermark" not in content:
            content += WATERMARK_CSS
        return content
    return f"""/* =============================================================================
 * Copyright (c) {YEAR} {COMPANY}. All rights reserved.
 * Author: {AUTHOR}, {COMPANY}
 * ============================================================================= */

""" + content + WATERMARK_CSS


WATERMARK_CSS = """
/* Copyright watermark — Embedded AI Design labs Pvt Ltd */
.copyright-watermark {
  position: fixed;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%) rotate(-35deg);
  font-size: 3.5rem;
  font-weight: 700;
  color: #1a56db;
  opacity: 0.05;
  pointer-events: none;
  z-index: 9999;
  white-space: nowrap;
  user-select: none;
  letter-spacing: 0.05em;
}

.copyright-notice,
.author-notice {
  font-size: 0.8rem;
  color: #94a3b8;
  margin: 0.25rem 0;
}

.author-notice {
  font-style: italic;
}

@media print {
  .copyright-watermark { opacity: 0.08; }
}
"""


def should_skip(path: Path) -> bool:
    return any(part in SKIP_DIRS for part in path.parts)


def main() -> None:
    updated = 0
    patterns = {
        "*.c": patch_c_file,
        "*.h": patch_c_file,
        "*.cpp": patch_c_file,
        "*.py": patch_py,
        "*.go": patch_go,
        "*.java": patch_java,
        "*.html": patch_html,
        "*.css": patch_css,
        "*.md": patch_md,
        "*.yml": patch_hash,
        "*.yaml": patch_hash,
        "*.tf": patch_hash,
        "*.sh": patch_hash,
        "*.ps1": patch_hash,
        "CMakeLists.txt": patch_hash,
        "pom.xml": patch_xml,
        "Dockerfile": patch_hash,
        "Dockerfile.*": patch_hash,
    }

    for rel, fn in patterns.items():
        if "*" in rel:
            files = list(ROOT.rglob(rel))
        else:
            files = list(ROOT.rglob(rel)) if rel != "CMakeLists.txt" else list(ROOT.rglob("CMakeLists.txt"))
            if rel == "Dockerfile":
                files = [p for p in ROOT.rglob("Dockerfile*") if p.is_file() and "Dockerfile" in p.name]

        for path in files:
            if should_skip(path) or path.name == "apply_copyright.py":
                continue
            try:
                text = path.read_text(encoding="utf-8")
            except (UnicodeDecodeError, OSError):
                continue
            new_text = fn(text)
            if new_text != text:
                path.write_text(new_text, encoding="utf-8", newline="\n")
                updated += 1
                print(f"updated: {path.relative_to(ROOT)}")

    print(f"\nDone. {updated} files updated.")


if __name__ == "__main__":
    main()
