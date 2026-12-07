# Linux prompt — exhaustive engine-only verification

Copy everything below this heading into an AI session on a Linux machine with a compiler and graphical X11 session.

---

You are helping verify the **engine only** of a 42 cub3D project. Work carefully and report evidence, not assumptions.

## Scope and boundaries

- The engine is in `src/engine/`.
- Its independent development harness and tests are in `tests/engine/`.
- The engine currently uses a hardcoded development scene, not `.cub` parsing.
- Do **not** modify or evaluate `src/parsing/`, `src/main.c`, or the root `Makefile` for this task.
- Do **not** create parser tests or describe parser integration as complete.
- Do **not** modify `PLAN.md` checkboxes unless I explicitly approve a result as verified.
- Do not hide failures or claim a test passed if it was not actually executed.
- Before making any code fix, show me the failing command, actual output, likely cause, and proposed change. Ask for confirmation first.
- Temporary changes for visual testing must be restored afterward. Show the final `git status --short`.

If a compiler, Make, MiniLibX dependency, `DISPLAY`, Norminette, or Valgrind is unavailable, mark the affected checks as **blocked**, not passed.

## 1. Baseline and build

From the repository root, run and record:

```sh
git status --short
cc --version
make --version
printf 'DISPLAY=%s\n' "$DISPLAY"
valgrind --version
norminette --version
```

Then run:

```sh
make -C tests/engine fclean
make -C tests/engine re
```

Confirm that:

- `cc` uses `-Wall -Wextra -Werror`;
- there are no compiler warnings or errors;
- `tests/engine/dev_scene` is produced;
- no parser source is compiled or linked.

Run the build again:

```sh
make -C tests/engine
```

Confirm there is no unnecessary recompilation or relinking.

## 2. Non-graphical engine tests

Run:

```sh
make -C tests/engine test
python tests/engine/test_fixtures.py
```

Expected test output:

```text
All pixel tests passed
All player and rotation tests passed
All raycasting tests passed
All texture tests passed
All movement tests passed
All event callback tests passed
```

Expected fixture result:

```text
All 4 engine texture fixtures passed.
```

Do not merely compare text. Investigate any crash, nonzero exit, timeout, or unexpected output.

The suite must exercise:

- little-endian and big-endian pixel access;
- padded image rows;
- negative and out-of-range pixel coordinates;
- all N/S/W/E spawn vectors and camera planes;
- perpendicular camera planes and unit direction vectors;
- center and angled DDA rays;
- positive perpendicular distances and anti-fisheye projection;
- invalid ray input and a map with no wall;
- texture reading, horizontal flipping, and vertical sampling;
- a wall taller than the frame;
- movement in all four orientations;
- diagonal normalization and opposing keys;
- wall collision and wall sliding;
- key press/release, focus reset, and close callbacks.

Run each non-graphical binary separately under Valgrind:

```sh
for test_bin in test_pixels test_player test_raycast test_texture test_movement test_events; do
  echo "=== $test_bin ==="
  valgrind --leak-check=full --show-leak-kinds=all \
    ./tests/engine/$test_bin || exit 1
done
```

Record every failure and every definitely/indirectly lost block.

## 3. Missing-display and argument errors

Run:

```sh
env -u DISPLAY ./tests/engine/dev_scene
```

Expected:

- exit status `1`;
- `Error` followed by `MiniLibX initialization failed`;
- no crash.

Repeat under Valgrind:

```sh
env -u DISPLAY valgrind --leak-check=full --show-leak-kinds=all \
  ./tests/engine/dev_scene
```

Test invalid development arguments:

```sh
./tests/engine/dev_scene 9
./tests/engine/dev_scene 0 extra
```

Confirm explicit errors, unsuccessful exits, and no unexpected window or crash. These arguments belong only to the development harness, not the final cub3D interface.

## 4. Texture-loading failure cleanup

For every index `0`, `1`, `2`, and `3`, run:

```sh
./tests/engine/dev_scene INDEX
```

Expected:

- exit status `1`;
- `Error` followed by `Texture image creation failed`;
- no segmentation fault or double free.

Then run each case under Valgrind:

```sh
for index in 0 1 2 3; do
  echo "=== bad texture $index ==="
  valgrind --leak-check=full --show-leak-kinds=all \
    ./tests/engine/dev_scene $index || test $? -eq 1
done
```

Pay particular attention to index `3`: NORTH, SOUTH, and WEST must be destroyed after EAST fails. Check for invalid frees as well as leaks.

Do not claim that window/image allocation failures were tested merely because `mlx_init()` failure was tested. Those later failure stages require a separate controlled fault-injection setup. If you cannot test them, mark them as code-reviewed only.

## 5. Visual startup and texture checks

Start:

```sh
./tests/engine/dev_scene
```

Verify all of the following by observation:

- The top half is sky blue and the bottom half is gray.
- Walls are textured, not solid-color placeholders.
- Nearby walls are taller than distant walls.
- Straight walls do not appear curved by fisheye distortion.
- No black/garbage texture strips, obvious flicker, or missing frame appears.
- The asymmetric texture marker is not accidentally mirrored.
- The initial north-facing camera sees the green south-facing center wall.

For S, W, and E visual checks, temporarily change both the spawn letter in the hardcoded map and `spawn_dir` in `tests/engine/dev_scene.c`. They must match. Rebuild with:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

Expected center faces:

| Spawn | Expected face |
|---|---|
| N | South/green |
| S | North/red |
| W | East/orange |
| E | West/blue |

Restore the original development scene afterward and rebuild.

## 6. Movement, rotation, and collision checks

During the visual run, test:

- W moves forward and S backward.
- A strafes left and D right without rotating.
- Left and right arrows rotate in their named directions.
- W+S cancels movement.
- A+D cancels movement.
- Left+right arrows cancel rotation.
- Diagonal movement is not faster than straight movement.
- Simultaneous movement and rotation work.
- Releasing keys stops the corresponding action.
- Walking into walls never enters them.
- Map boundaries cannot be crossed.
- Diagonal wall approaches preserve the valid x/y component and slide.
- Corners do not trap the camera inside a wall or cause invalid texture reads.
- Very close walls do not crash, flicker, or produce out-of-bounds texture pixels.

The C unit tests cover all spawn orientations. Do not claim every orientation was visually tested unless you actually perform those visual runs.

## 7. Window events and clean shutdown

Test ESC and the red cross independently. Both must:

- leave the MLX loop;
- destroy resources;
- exit successfully;
- avoid a second cleanup or double free.

Run Valgrind once for an ESC exit and once for a red-cross exit:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

Valgrind waits while the window is open. Perform the required close action, then inspect the final report.

Also test:

1. Minimize and restore.
2. Switch focus away and back.
3. Hold W, switch focus, release W outside the game, and return. Movement must not remain stuck.
4. Repeat with an arrow key; rotation must not remain stuck.
5. Minimize/restore while moving and rotating.
6. Run for several minutes with repeated input to detect flicker, slowdown, unexpected exits, or accumulating leaks.

`expose_window()` should redisplay the current frame without advancing gameplay.

## 8. Additional engine edge cases

Use temporary development-only changes only with my approval, and restore them afterward:

- Replace one XPM with malformed text; loading must fail cleanly.
- Use a missing texture path; loading must fail cleanly.
- Change window dimensions in `src/engine/engine.h`; verify projection, drawing limits, and texture sampling.
- Temporarily lower the movement speed to inspect collision behavior precisely.
- Temporarily raise it to test that collision checks still prevent wall crossing.
- Change `CAMERA_PLANE`; verify that FOV changes without breaking direction/plane orientation.
- Test extremely close walls and all four wall orientations.
- Run DDA against the no-wall safety case and invalid map cells through the unit harness.

Do not use malformed production parser files for this task; this is an engine-only test harness.

## 9. Sanitizers and Norm

Where supported, add an AddressSanitizer/UndefinedBehaviorSanitizer build of the engine tests without hiding compiler warnings. Report the exact flags and results. If sanitizer support is unavailable, mark it blocked.

Run Norminette on the engine files and any test files that will be submitted:

```sh
norminette src/engine tests/engine/*.c tests/engine/*.h cub3d.h
```

Report every error accurately. A formatting check is not a Norminette pass. Do not modify Hamdan's parser files to address them.

## 10. Final report

Return a structured report with:

1. Environment and tool versions.
2. Exact commands executed.
3. Pass/fail/blocked status for each test.
4. Actual compiler, test, MLX, and error output for failures.
5. Valgrind summaries for every normal and error exit.
6. Any definitely/indirectly lost blocks and their stack traces.
7. Third-party still-reachable allocations listed separately from project leaks.
8. Visual checks personally observed versus checks covered only by unit tests.
9. Untested failure stages and limitations.
10. Final `git status --short` proving temporary changes were restored.

Do not call the engine “fully tested” unless every required check has evidence. Do not call the full cub3D project complete: parser integration is outside this task and remains for later.
