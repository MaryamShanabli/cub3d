#!/usr/bin/env python3
"""Validate the small XPM fixtures used only by the engine tests."""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
TEXTURES = ROOT / "tests" / "engine" / "fixtures" / "textures"
DIRECTIONS = ("north", "south", "east", "west")


def check_xpm(path: Path) -> None:
    text = path.read_text(encoding="ascii")
    strings = re.findall(r'"([^"\n]*)"', text)
    assert text.startswith("/* XPM */"), f"{path}: missing XPM marker"
    assert strings, f"{path}: no XPM data"
    header = strings[0].split()
    assert len(header) == 4, f"{path}: bad XPM header"
    width, height, color_count, cpp = map(int, header)
    assert min(width, height, color_count, cpp) > 0, f"{path}: bad size"
    assert len(strings) == 1 + color_count + height, f"{path}: bad row count"
    symbols = set()
    for color_line in strings[1:1 + color_count]:
        match = re.fullmatch(r"(.{%d}) c #([0-9A-Fa-f]{6})" % cpp, color_line)
        assert match, f"{path}: bad color line: {color_line}"
        symbols.add(match.group(1))
    assert len(symbols) == color_count, f"{path}: duplicate color symbol"
    for row in strings[1 + color_count:]:
        assert len(row) == width * cpp, f"{path}: bad pixel row width"
        pixels = [row[i:i + cpp] for i in range(0, len(row), cpp)]
        assert all(pixel in symbols for pixel in pixels), f"{path}: unknown pixel"


def main() -> None:
    for direction in DIRECTIONS:
        texture = TEXTURES / f"{direction}.xpm"
        check_xpm(texture)
        print(f"OK: {texture.relative_to(ROOT)}")
    print("All 4 engine texture fixtures passed.")


if __name__ == "__main__":
    main()
