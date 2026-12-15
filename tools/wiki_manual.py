#!/usr/bin/env python3
"""Validate and stage the reviewed operation manual. Standard library only."""
import argparse
import json
import re
import shutil
import subprocess
import xml.etree.ElementTree as ET
from pathlib import Path
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "docs" / "wiki"
MARKER = "<!-- Generated Pocket FX operation manual from docs/wiki; edit the source repository. -->"
LINK = re.compile(r"\]\(([^)]+)\)")
REPO = "zentreq/pocket-fx-vibe"


def validate(base=None):
    pages = sorted(SOURCE.glob("*.md"))
    assets = sorted((SOURCE / "assets").glob("*.svg"))
    names = {p.name for p in pages}
    assert {"Home.md", "_Sidebar.md", "_Footer.md", "Revision-history.md"} <= names
    index = (SOURCE / "Home.md").read_text()
    sidebar = (SOURCE / "_Sidebar.md").read_text()
    version = json.loads((ROOT / "firmware/pocket-fx-vibe/firmware.json").read_text())["version"]
    assert version in index, f"Home.md must identify firmware {version}"
    used = set()
    for page in pages:
        content = page.read_text()
        if page.name not in {"Home.md", "_Sidebar.md", "_Footer.md"}:
            assert f"({page.name})" in index, f"Missing index entry: {page.name}"
            assert f"({page.name})" in sidebar, f"Missing sidebar entry: {page.name}"
            assert "(Home.md)" in content, f"No index link: {page.name}"
        if re.match(r"^\d{2}-", page.name) and not page.name.startswith("13-"):
            assert version in content, f"Update version banner in {page.name}"
        for match in LINK.finditer(content):
            target = urlsplit(match.group(1))
            if target.scheme or not target.path:
                continue
            path = (page.parent / unquote(target.path)).resolve()
            assert path.is_relative_to(SOURCE.resolve()) and path.is_file(), f"{page.name}: broken link {match.group(1)}"
            if path.suffix == ".svg":
                used.add(path)
    for asset in assets:
        root = ET.parse(asset).getroot()
        assert root.tag == "{http://www.w3.org/2000/svg}svg", f"Not SVG: {asset}"
        assert root.get("viewBox"), f"No viewBox: {asset}"
        for el in root.iter():
            assert el.tag.split("}")[-1] not in {"script", "foreignObject"}, f"Executable or embedded HTML: {asset}"
            assert not any(key.lower().startswith("on") for key in el.attrib), f"Event attribute: {asset}"
        assert asset.resolve() in used, f"Unreferenced diagram: {asset}"
    if base and re.fullmatch(r"[0-9a-f]{40,64}", base) and set(base) != {"0"}:
        # Fail rather than silently bypassing an unavailable base commit.
        changed = subprocess.check_output(["git", "diff", "--name-only", base, "HEAD"], cwd=ROOT, text=True).splitlines()
        firmware_change = any(p.startswith(("firmware/", "controllers/")) for p in changed)
        if firmware_change:
            history = "docs/wiki/Revision-history.md"
            assert history in changed, "Firmware/controller change must update manual revision history in the same change"
            changed_chapter = any(p.startswith("docs/wiki/") and p.endswith(".md") and p != history for p in changed)
            if not changed_chapter:
                diff = subprocess.check_output(["git", "diff", base, "HEAD", "--", history], cwd=ROOT, text=True)
                assert any(line.startswith("+") and "No operational change:" in line for line in diff.splitlines()), "Update the affected manual chapter(s), or record No operational change: with reason"
    print(f"Manual validation passed: {len(pages)} Markdown files, {len(assets)} SVG diagrams, firmware {version}")


def stage(destination, sha):
    assert re.fullmatch(r"[0-9a-f]{40}", sha), "Expected full source commit SHA"
    destination = destination.resolve()
    assert (destination / ".git").exists(), "Destination must be a cloned Wiki repository"
    assert destination != ROOT, "Refusing to overwrite source repository"
    # Preserve unmanaged wiki pages. If the owner already created a Home or
    # sidebar/footer, archive it once before replacing the managed entry.
    generated = {}
    for page in sorted(SOURCE.glob("*.md")):
        def wiki_link(match):
            url = match.group(1)
            parts = urlsplit(url)
            if parts.scheme or not parts.path:
                return match.group(0)
            if parts.path.endswith(".md"):
                return "](" + Path(parts.path).stem + ("#" + parts.fragment if parts.fragment else "") + ")"
            if parts.path.startswith("assets/"):
                return f"](https://raw.githubusercontent.com/{REPO}/{sha}/docs/wiki/{parts.path})"
            return match.group(0)
        generated[page.name] = MARKER + "\n\n" + LINK.sub(wiki_link, page.read_text())
    for name in generated:
        path = destination / name
        if path.exists() and not path.read_text().startswith(MARKER):
            if name in {"Home.md", "_Sidebar.md", "_Footer.md"}:
                backup = destination / ("Before-manual-" + name.lstrip("_"))
                if backup.exists():
                    raise RuntimeError(f"Unmanaged collision: {name}; backup already exists, resolve manually")
                shutil.copy2(path, backup)
                print(f"Preserved prior {name} as {backup.name}")
            else:
                raise RuntimeError(f"Unmanaged Wiki page collision: {name}; resolve before publication")
    for path in destination.glob("*.md"):
        if path.name not in generated and path.read_text().startswith(MARKER):
            path.unlink()
    for name, content in generated.items():
        (destination / name).write_text(content)
    # SVG images are served directly from the immutable source commit.
    print(f"Staged {len(generated)} Wiki pages from {sha}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--base")
    parser.add_argument("--stage", type=Path)
    parser.add_argument("--sha")
    args = parser.parse_args()
    validate(args.base)
    if args.stage:
        stage(args.stage, args.sha or "")
