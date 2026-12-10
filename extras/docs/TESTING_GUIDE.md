# Engine Testing Guide

This guide is for testing **Maryam's engine only** on Linux. The engine currently uses a hardcoded development scene in `tests/engine/`; it does not read `.cub` files. Parser integration and final root-program testing come later.

For every step, run the command, compare the actual result with the success criteria, and record any failure. Do not treat a test as passed merely because its command was entered.

## 1. Requirements

Use a Linux machine with:

- `cc` and `make`;
- X11 and Xext development libraries;
- a working graphical session and `DISPLAY`;
- Python for fixture validation;
- Valgrind for memory checks.

Run all commands from the repository root.

## 2. Build the engine development binary

Run:

```sh
make -C tests/engine fclean
make -C tests/engine re
```

### Success looks like

- Compilation finishes with no errors or warnings.
- The command uses `cc -Wall -Wextra -Werror`.
- `tests/engine/dev_scene` exists.
- No parser files are compiled or linked.

Run the build once more:

```sh
make -C tests/engine
```

Success means it does not unnecessarily recompile or relink everything.

## 3. Run non-graphical tests

Run:

```sh
make -C tests/engine test
```

### Success looks like

```text
All pixel tests passed
All player and rotation tests passed
All raycasting tests passed
All texture tests passed
All movement tests passed
All event callback tests passed
```

Every test binary must also return exit status `0`. A crash, timeout, failure message, or nonzero exit is not a pass.

These tests cover:

- Pixel memory, endianness, row padding, and bounds.
- N/S/W/E player positions, directions, and camera planes.
- Center and angled DDA rays, wall distances, and projection.
- Texture reading, flipping, and vertical sampling.
- Movement, diagonal normalization, collisions, and wall sliding.
- Key state, focus reset, and close callbacks.

Validate the XPM fixtures separately:

```sh
python tests/engine/test_fixtures.py
```

### Success looks like

```text
OK: tests/engine/fixtures/textures/north.xpm
OK: tests/engine/fixtures/textures/south.xpm
OK: tests/engine/fixtures/textures/east.xpm
OK: tests/engine/fixtures/textures/west.xpm
All 4 engine texture fixtures passed.
```

The paths may use Linux-style `/` separators, which is expected.

## 4. Start the visual test

Run:

```sh
./tests/engine/dev_scene
```

The hardcoded player starts facing north in a small enclosed map.

### Success on the first frame

- The top half of the window is sky blue.
- The bottom half is gray.
- Textured walls appear over the background.
- There are no garbage pixels, black texture strips, or obvious flickering.
- Nearby walls are taller than distant walls.
- Straight walls do not appear curved by fisheye distortion.
- The texture's asymmetric marker is not accidentally mirrored.
- The center wall is green: a north-facing player sees the north wall's south-facing surface.

The fixture colors are:

| Texture | Color |
|---|---|
| North | Red |
| South | Green |
| West | Blue |
| East | Orange |

## 5. Test other spawn directions visually

Temporarily edit `tests/engine/dev_scene.c`. Change both:

1. The spawn letter in the hardcoded map.
2. `game->scene.spawn_dir`.

They must match. Rebuild and run:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

### Success by spawn

| Spawn | Expected center face |
|---|---|
| N | South/green |
| S | North/red |
| W | East/orange |
| E | West/blue |

The player should look into the map, not into an invalid cell or outside it. Restore the original development scene and rebuild after these checks.

## 6. Test floor and ceiling colors

Temporarily change `floor_color` and `ceil_color` in `tests/engine/dev_scene.c`, then rebuild and run.

### Success looks like

- The floor changes to the requested color without affecting the ceiling.
- The ceiling changes to the requested color without affecting the floor.
- Walls and textures remain unchanged.
- There is no leftover old color in rows that should have been redrawn.

Restore the original values afterward.

## 7. Test movement and rotation

Use these controls:

| Input | Expected action |
|---|---|
| `W` | Move forward |
| `S` | Move backward |
| `A` | Strafe left |
| `D` | Strafe right |
| `Left arrow` | Rotate left |
| `Right arrow` | Rotate right |
| `ESC` | Clean shutdown |
| Red cross | Clean shutdown |

### Success looks like

- W moves toward the center wall; S moves away from it.
- A and D move sideways without rotating the camera.
- Left and right arrows rotate in their named directions.
- W+S cancels movement.
- A+D cancels movement.
- Left+right arrows cancel rotation.
- Diagonal movement is not faster than straight movement.
- Movement and rotation work together.
- Releasing a key stops its action.
- Movement remains smooth during an extended run.

## 8. Test collisions and corners

Try every wall and several corners, both straight-on and diagonally.

### Success looks like

- The player cannot enter a wall or leave the map.
- A small safety gap remains between the camera and walls.
- Diagonal movement preserves the valid x/y component, allowing wall sliding.
- Corners do not trap the camera inside a wall.
- Very close walls do not cause flickering, invalid texture reads, or a crash.

Also try increased/decreased `MOVE_SPEED` only as a temporary development experiment. Restore the constant afterward.

## 9. Test window behavior

Perform each action separately.

### ESC and red cross

Success means each action:

- Leaves the MLX loop.
- Closes the window.
- Exits successfully.
- Does not double free or unexpectedly crash.

### Focus and minimize

- Minimize and restore: the scene remains visible.
- Switch focus away and back: the engine remains responsive.
- Hold W, switch focus, release W outside the game, then return: movement must not remain stuck.
- Repeat with an arrow key: rotation must not remain stuck.
- Expose/redraw must not unexpectedly move the player.

Repeat these actions while moving and rotating to check for flicker, slowdown, or unexpected exits.

## 10. Test texture-loading failures

The development binary accepts an optional texture index from `0` to `3`:

```sh
./tests/engine/dev_scene 0
./tests/engine/dev_scene 1
./tests/engine/dev_scene 2
./tests/engine/dev_scene 3
```

Each argument replaces that texture path with a nonexistent file.

### Success looks like

- Exit status is `1`.
- Standard error contains:

```text
Error
Texture image creation failed
```

- There is no segmentation fault, double free, or unexpected successful window.

Index `3` is especially important: three textures load before EAST fails, so it tests destruction of previously loaded images.

Test invalid development arguments too:

```sh
./tests/engine/dev_scene 9
./tests/engine/dev_scene 0 extra
```

Success means explicit errors and unsuccessful exits, not a crash.

## 11. Test missing graphical display

Run:

```sh
env -u DISPLAY ./tests/engine/dev_scene
```

### Success looks like

```text
Error
MiniLibX initialization failed
```

The exit status must be `1`, and the program must not segfault.

This tests `mlx_init()` failure. It does not prove that later window/image allocation failures were runtime-tested; those need controlled fault injection.

## 12. Run leak checks

### Normal exits

Run:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

Close once with ESC. Repeat and close with the red cross.

### Texture failure paths

Run:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene 0
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene 1
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene 2
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene 3
```

### Missing display

Run:

```sh
env -u DISPLAY valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

### Non-graphical tests

Run:

```sh
for test_bin in test_pixels test_player test_raycast test_texture test_movement test_events; do
  echo "=== $test_bin ==="
  valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/$test_bin || exit 1
done
```

### Leak-check success looks like

- No invalid reads, invalid writes, invalid frees, or double frees.
- No definitely lost or indirectly lost project allocations.
- Error paths still exit with their expected statuses.
- Third-party X11 still-reachable allocations are recorded separately from real project leaks, not used as an excuse to ignore leaks.

## 13. Final success criteria

The engine is ready for its next review only when:

- The build succeeds with all required warning flags.
- Every non-graphical test passes.
- All four texture fixtures validate.
- All four spawn directions behave correctly.
- Textures and floor/ceiling colors render correctly.
- Movement, rotation, collisions, and corners behave correctly.
- ESC and red cross both close cleanly.
- Focus and minimize behavior does not break rendering or leave stuck keys.
- Every tested error path prints an explicit error and exits correctly.
- Valgrind shows no project leaks or invalid memory operations in the tested paths.
- Temporary development-scene edits have been restored.

`LINUX_TEST_PROMPT.md` contains a more exhaustive prompt for a second verification pass and a structured test report.
