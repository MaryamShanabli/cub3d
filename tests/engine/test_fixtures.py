#!/usr/bin/env python3
"""Validate the small engine-development XPM and map fixtures."""

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
FIXTURES = ROOT / "tests" / "engine" / "fixtures"
DIRECTIONS = ("north", "south", "east", "west")
SPAWN_CHARS = {name: name[0].upper() for name in DIRECTIONS}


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


def check_elements(lines: list[str]) -> None:
    identifiers = ("NO", "SO", "WE", "EA", "F", "C")
    for identifier in identifiers:
        matches = [line for line in lines if line.startswith(identifier + " ")]
        assert len(matches) == 1, f"expected one {identifier} element"
    for identifier in ("NO", "SO", "WE", "EA"):
        line = next(line for line in lines if line.startswith(identifier + " "))
        texture = line[3:].strip()
        assert (ROOT / texture).is_file(), f"missing texture: {texture}"
    for identifier in ("F", "C"):
        line = next(line for line in lines if line.startswith(identifier + " "))
        channels = line[2:].split(",")
        assert len(channels) == 3, f"{identifier}: expected three channels"
        assert all(channel.isdigit() and 0 <= int(channel) <= 255
                   for channel in channels), f"{identifier}: bad RGB value"


def check_map(path: Path, expected_spawn: str) -> None:
    lines = path.read_text(encoding="ascii").splitlines()
    map_start = next((i for i, line in enumerate(lines)
                      if line.startswith("1")), None)
    assert map_start is not None, f"{path}: no map"
    check_elements(lines[:map_start])
    grid = lines[map_start:]
    assert all(grid), f"{path}: empty line inside map"
    assert all(char in "01NSEW" for row in grid for char in row), \
        f"{path}: invalid map character"
    spawns = [(x, y, char) for y, row in enumerate(grid)
              for x, char in enumerate(row) if char in "NSEW"]
    assert len(spawns) == 1, f"{path}: expected exactly one spawn"
    assert spawns[0][2] == expected_spawn, f"{path}: wrong spawn direction"
    for y, row in enumerate(grid):
        for x, char in enumerate(row):
            if char == "1":
                continue
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if dx == 0 and dy == 0:
                        continue
                    ny, nx = y + dy, x + dx
                    assert 0 <= ny < len(grid) and 0 <= nx < len(grid[ny]), \
                        f"{path}: open map at {(x, y)}"
                    assert grid[ny][nx] != " ", f"{path}: space beside open tile"


def main() -> None:
    for direction in DIRECTIONS:
        texture = FIXTURES / "textures" / f"{direction}.xpm"
        scene = FIXTURES / "maps" / f"valid_{direction}.cub"
        check_xpm(texture)
        check_map(scene, SPAWN_CHARS[direction])
        print(f"OK: {texture.relative_to(ROOT)}")
        print(f"OK: {scene.relative_to(ROOT)}")
    print("All 8 engine fixture files passed.")


if __name__ == "__main__":
    main()
