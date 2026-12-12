*This project has been created as part of the 42 curriculum by mshanabl, helfayez.*

# cub3D

## Description

cub3D is a 42 project about creating a first-person view inside a maze with C, MiniLibX, and raycasting. The goal is to turn a two-dimensional map into a three-dimensional-looking scene with directional wall textures, floor and ceiling colors, and player movement.

## Instructions

### Requirements

A Linux environment with X11 and its extension library (`libX11`, `libXext`), plus `cc` and `make`.

### Build

```sh
make
```

This builds `cub3D` together with the bundled MiniLibX and libft. Use `make clean`, `make fclean`, or `make re` to clean or rebuild.

### Run

```sh
./cub3D path/to/map.cub
```

For example:

```sh
./cub3D maps/valid/test.cub
```

Controls:

- `W`, `A`, `S`, `D`: move through the maze.
- `Left` / `Right` arrows: rotate the view.
- `ESC` or the window's red cross: quit cleanly.

## Resources

### Raycasting and graphics

- [Lode Vandevenne's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html) — DDA, camera planes, wall projection, and textured raycasting.
- [MiniLibX documentation](https://harm-smits.github.io/42docs/libs/minilibx) and the bundled `mlx.h` — windows, images, hooks, and the event loop.
- [Xlib Programming Manual](https://tronche.com/gui/x/xlib/) — X11 events and window behavior relevant to MiniLibX.
- [Wolfenstein 3D on Wikipedia](https://en.wikipedia.org/wiki/Wolfenstein_3D) — historical context for the project.

### AI use

AI was used as a learning and review aid, not to generate the project blindly. It helped with:

- Parsing: reviewing edge cases (map closure, color ranges, texture paths) and generating test maps.
- Engine: explaining raycasting, DDA, texture projection, and camera-plane mathematics.
- Code review: checking movement, collision, and cleanup paths.
- Documentation and tests: drafting the README and planning the parser/engine test matrix.

The authors reviewed, tested, and can explain all submitted code.
