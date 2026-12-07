# cub3D Engine — Understanding It Step by Step

This guide follows Maryam's engine work as it is built. **Batches 0 through 7 have code in place**: development scene, MLX initialization and cleanup, pixel and texture rendering, DDA raycasting, textured walls, movement/rotation, and the complete ESC/red-cross/focus/expose event flow. Parser integration and the final root build are intentionally left for later. The engine still needs to be compiled and tested on Linux before runtime behavior is called verified.

The standard 42 headers are left out of the guide's code snippets. Also, instead of dumping complete files, we will look at a few lines at a time and connect each piece to the bigger picture.

---

## 1. First, what happens when somebody runs the program?

Imagine the evaluator runs:

```sh
./cub3D maps/example.cub
```

The whole journey looks like this:

```text
The .cub file
     |
     v
Hamdan's parser checks it and fills t_scene
     |
     v
Maryam's engine receives the finished scene
     |
     v
Put the player inside the map and create the MLX window
     |
     v
Keep producing frames while the window is open
     |
     +--> Read which keys are held
     +--> Move or rotate the player
     +--> Cast rays and draw the view
     +--> Show the finished image
     |
     v
ESC or the red cross closes the window
     |
     v
Free everything and exit
```

That is the whole program. Everything else we learn is just one of those steps explained in more detail.

The most important boundary is this:

> **The parser prepares the scene. The engine brings that scene to life.**

The engine does not need to understand the original text file. It only needs the finished `t_scene`.

---

## 2. How can a 2D map look 3D?

Here is our small development map:

```text
111111111
100000001
1000N0001
100000001
111111111
```

- `1` means a wall.
- `0` means empty space where the player can be.
- `N` means the player starts there, facing north.

At this point, the map is only characters in memory. There is nothing 3D about it yet.

### 2.1 Finding a position in the map

Think of moving through the map like this:

- `x` tells us how far **right** to go.
- `y` tells us how far **down** to go.

Our `N` is here:

```text
         x = 0  1  2  3  4  5  6  7  8
y = 2        1  0  0  0  N  0  0  0  1
```

It is four characters right and two rows down, so:

```c
spawn_x = 4;
spawn_y = 2;
```

In memory, every map row is one string:

```c
grid[0] = "111111111";
grid[1] = "100000001";
grid[2] = "1000N0001";
```

The first bracket chooses the row. The second bracket chooses the character inside that row:

```c
grid[2][4] == 'N'
```

Therefore, the normal access pattern is:

```c
map.grid[y][x]
```

> **Evaluation question: why is it `grid[y][x]` and not `grid[x][y]`?**
>
> Because the outer array contains rows. `grid[y]` selects a row, and `[x]` selects a column inside that row. Also, `y` measures vertical position and `x` measures horizontal position, matching MLX window coordinates.

### 2.2 The player is a camera inside this grid

Later, we will place the camera at the center of the spawn tile:

```text
player position = (4.5, 2.5)
```

We add `0.5` because tile `(4, 2)` covers the area from `4` to `5` on x and from `2` to `3` on y. Its center is `(4.5, 2.5)`.

The player also needs a viewing direction. Facing north means looking toward decreasing `y` in our map:

```text
direction = (0, -1)
```

Movement and rotation later become understandable vector operations instead of mysterious formulas.

### 2.3 One screen column needs one ray

Our window will be 800 pixels wide. For each vertical screen column, we cast one ray from the player into the 2D map:

```text
screen column 0   -> one ray
screen column 1   -> one ray
...
screen column 799 -> one ray
```

Each ray asks:

> “Starting from the player and looking in this direction, which wall do I hit first, and how far away is it?”

We use **DDA** to move through the grid cells until the ray reaches a `1`.

Then comes the 3D illusion:

- A nearby wall is drawn tall.
- A faraway wall is drawn short.
- Ceiling is drawn above the wall.
- Floor is drawn below the wall.
- A texture gives the wall its surface appearance.

Do this for all 800 columns and the flat map becomes a first-person view.

> **Evaluation question: why do we cast one ray per screen column?**
>
> Because every ray calculates the wall slice shown in that column. Together, those slices form the complete image. The number therefore follows the window width: our 800-pixel-wide window uses 800 rays per frame.

---

## 3. Where the parser stops and the engine starts

Hamdan's finished parser will give us a `t_scene` containing:

```text
Texture paths       -> which XPM files to load
Floor/ceiling colors -> which colors to draw
Map grid + size      -> where walls and empty spaces are
Spawn tile + letter  -> where the player starts and looks
```

The parser is still being built. So, for engine development, we made a small fake parser result under `tests/engine/`.

That lets us build and test the engine without changing Hamdan's files or waiting for the parser to be finished.

Our development flow is:

```text
dev_init_scene()
     |
     +--> Allocate four texture paths
     +--> Allocate the map and its rows
     +--> Set colors
     +--> Set the spawn
     |
     v
The engine can later use this just like a real t_scene
```

These development values will disappear from the final program. The real parser will supply them instead.

> **Evaluation question: why not put the temporary scene in Hamdan's parser files?**
>
> Because that would mix the two parts and create conflicts during integration. The temporary scene belongs only to the engine test harness. The final engine will read the same `t_scene` fields regardless of who filled them.

---

## 4. Memory ownership before we write more code

There are two different kinds of resources in the project.

### Scene resources

The parser allocates texture-path strings, map rows, and the map-grid array. Scene cleanup frees them.

### Engine resources

The engine will create the MLX connection, window, frame image, and texture images. `free_engine()` frees those.

At shutdown, the common cleanup connects both parts:

```text
free_all(game)
     |
     +--> free the scene
     +--> free the engine resources
```

A texture path and a texture image are not the same thing:

```text
"north.xpm" string  --MLX loads it-->  image in MLX
       |                                    |
scene owns this string             engine owns this image
```

> **Evaluation question: when the engine destroys a texture image, should it also free that texture's path?**
>
> No. The image belongs to the engine, but the path string belongs to the scene. Each owner frees its own resource exactly once.

---

## 5. Batch 0: building the temporary scene

Now we can look at the actual code. Remember: no window or raycasting exists yet. We are preparing reliable input for the engine and making sure its allocations can be cleaned up.

### 5.1 Start with a completely empty `t_game`

In `tests/engine/dev_main.c`, we begin with:

```c
t_game	game;

ft_bzero(&game, sizeof(game));
```

`t_game` will eventually contain many pointers. Before initialization, a local variable contains unknown old stack data. Zeroing it gives us a known starting state:

```text
mlx pointer       = NULL
window pointer    = NULL
image pointers    = NULL
map grid          = NULL
numeric fields    = 0
key states        = 0
```

This is especially useful when setup fails halfway through. Cleanup can inspect a pointer instead of accidentally using garbage.

> **Evaluation question: why zero the whole `t_game` before initialization?**
>
> Because cleanup must be safe after partial setup. Null pointers and zeroed fields tell us exactly what has not been created yet and prevent invalid frees.

### 5.2 Create the scene, or take one error path

The next small piece is:

```c
if (!dev_init_scene(&game))
	exit_error(&game, "Could not create the development scene");
```

`dev_init_scene()` has two possible results:

- `1`: the complete scene was created.
- `0`: an allocation failed somewhere.

On failure, `exit_error()` handles the partial scene, prints the error, and exits. The initialization helpers do not each invent their own cleanup route.

On success, the current harness prints confirmation and cleans up:

```c
ft_putendl_fd("Development scene is ready", 1);
free_all(&game);
return (0);
```

The flow is therefore:

```text
success: create scene -> use it -> free it -> return 0
failure: partial scene -> free what exists -> print Error -> exit 1
```

> **Evaluation question: why return `0` from an initialization helper instead of immediately exiting deep inside it?**
>
> Returning a status lets the top level choose one consistent error path. That makes ownership and cleanup easier to follow and avoids several slightly different cleanup implementations.

### 5.3 Fill in the simple scene values

Inside `dev_init_scene()`, the non-pointer fields are straightforward:

```c
game->scene.floor_color = 0x00646464;
game->scene.ceil_color = 0x0087CEEB;
game->scene.spawn_x = 4;
game->scene.spawn_y = 2;
game->scene.spawn_dir = 'N';
```

The colors use MLX's `0x00RRGGBB` arrangement:

- floor `0x00646464`: gray;
- ceiling `0x0087CEEB`: sky blue.

The spawn values point to the `N` in our small map. Later, the engine will turn `(4, 2, 'N')` into position `(4.5, 2.5)` and direction `(0, -1)`.

Then the function builds the pointer-owning parts:

```c
if (!dev_init_textures(game))
	return (0);
if (!dev_init_map(game))
	return (0);
return (1);
```

If either step fails, earlier allocations remain stored inside `game`, so `free_all()` can still find and free them.

### 5.4 Give the scene four texture paths

First, we choose one path for each direction:

```c
paths[NORTH] = "tests/engine/fixtures/textures/north.xpm";
paths[SOUTH] = "tests/engine/fixtures/textures/south.xpm";
paths[WEST] = "tests/engine/fixtures/textures/west.xpm";
paths[EAST] = "tests/engine/fixtures/textures/east.xpm";
```

The enum values from `cub3d.h` make the indexes meaningful. We do not need to remember that north is index `0`, south is `1`, and so on.

Next, we copy each path into scene-owned heap memory:

```c
i = 0;
while (i < 4)
{
	game->scene.tex_path[i] = ft_strdup(paths[i]);
	if (!game->scene.tex_path[i])
		return (0);
	i++;
}
return (1);
```

The original `paths` entries are string literals. We must not free those. `ft_strdup()` creates allocated copies, and those copies belong to the scene.

If one duplication fails, the function returns `0`. Earlier successful copies are still safely stored in `game->scene.tex_path`.

> **Evaluation question: why duplicate hardcoded strings that already exist?**
>
> The real parser will return allocated strings. Duplicating our test strings makes the harness follow the same ownership and cleanup behavior as the final program.

### 5.5 Build the map rows

First, we describe the map as five strings:

```c
rows[0] = "111111111";
rows[1] = "100000001";
rows[2] = "1000N0001";
rows[3] = "100000001";
rows[4] = "111111111";
```

Then we allocate an array of six row pointers:

```c
game->scene.map.grid = ft_calloc(6, sizeof(char *));
if (!game->scene.map.grid)
	return (0);
```

Why six pointers for five rows?

```text
grid[0] -> row 0
grid[1] -> row 1
grid[2] -> row 2
grid[3] -> row 3
grid[4] -> row 4
grid[5] -> NULL
```

The final null pointer tells cleanup and other loops where the row array ends. `ft_calloc()` also zeroes every slot, which is helpful if only some rows get allocated.

Now we duplicate the rows one by one:

```c
i = 0;
while (i < 5)
{
	game->scene.map.grid[i] = ft_strdup(rows[i]);
	if (!game->scene.map.grid[i])
		return (0);
	i++;
}
```

Finally, after all rows exist, we record the dimensions:

```c
game->scene.map.width = 9;
game->scene.map.height = 5;
return (1);
```

Width counts columns inside a row. Height counts rows.

> **Evaluation question: what happens if row three fails to allocate?**
>
> `dev_init_map()` returns `0`. Rows zero, one, and two are still in the grid, the next slot is null because of `ft_calloc()`, and the common cleanup can free the partial map without guessing what succeeded.

---

## 6. Cleaning up the scene we just built

Cleanup follows the allocations in reverse: free things inside a container first, then free the container.

### 6.1 Free the map rows, then the grid

We first handle the case where the grid was never created:

```c
if (!map->grid)
	return ;
```

If it exists, each allocated row is freed:

```c
i = 0;
while (map->grid[i])
{
	free(map->grid[i]);
	i++;
}
```

Only after the rows are gone do we free the array that held their pointers:

```c
free(map->grid);
map->grid = NULL;
map->width = 0;
map->height = 0;
```

Setting the grid pointer to null makes the cleaned state explicit and reduces the risk of a second cleanup trying to reuse a dangling pointer.

### 6.2 Free the four paths and delegate map cleanup

`dev_free_scene()` handles the other scene allocations:

```c
i = 0;
while (i < 4)
{
	free(scene->tex_path[i]);
	scene->tex_path[i] = NULL;
	i++;
}
dev_free_map(&scene->map);
```

Calling `free()` with a null pointer is valid and does nothing. That is why this loop is safe even if texture initialization stopped early.

> **Evaluation question: why do we free rows before freeing `map.grid`?**
>
> `map.grid` stores the addresses of the rows. If we free the array first, we lose those addresses and can no longer reach the rows to free them, causing leaks.

---

## 7. Connecting scene cleanup, engine cleanup, and errors

### 7.1 Batch 0 started with an empty engine stub

During Batch 0, before MLX resources existed, the harness used:

```c
void	free_engine(t_game *game)
{
	(void)game;
}
```

There was nothing for it to destroy. `(void)game` explicitly marked the parameter as intentionally unused.

**Batch 1 has now removed that stub from the development build.** The harness links the real `src/engine/cleanup.c`, which we will walk through below.

### 7.2 `free_all()` joins both ownership areas

```c
void	free_all(t_game *game)
{
	if (!game)
		return ;
	dev_free_scene(&game->scene);
	free_engine(game);
}
```

A null game pointer is ignored. Otherwise, the scene is cleaned and then the engine is cleaned.

The final project will use Hamdan's real `free_scene()` instead of `dev_free_scene()`, but the idea stays the same.

### 7.3 `exit_error()` is the fatal-error route

```c
void	exit_error(t_game *game, char *msg)
{
	free_all(game);
	ft_putstr_fd("Error\n", 2);
	if (msg)
		ft_putendl_fd(msg, 2);
	else
		ft_putendl_fd("Unknown engine error", 2);
	exit(1);
}
```

This gives configuration and initialization failures one consistent flow:

```text
free what exists
     |
print Error + a useful message to stderr
     |
exit unsuccessfully
```

The function returns `void`, but more importantly, it **does not return at all** because `exit(1)` terminates the process.

A normal ESC/window-close exit will eventually use the same cleanup but return success instead of taking this fatal-error route.

> **Evaluation question: why print to file descriptor 2?**
>
> File descriptor 2 is standard error. Error diagnostics belong there rather than being mixed with normal program output on standard output.

---

## 8. Preparing the contracts for the next batches

We also added `src/engine/engine.h`. It does not render anything yet; it centralizes values and types that later code will use.

### 8.1 Window and player settings

```c
# define WIN_WIDTH 800
# define WIN_HEIGHT 600
# define WIN_TITLE "cub3D"
# define CAMERA_PLANE 0.66
# define MOVE_SPEED 0.05
# define ROT_SPEED 0.05
```

Keeping these in one place means a small evaluation change—such as adjusting speed or field of view—does not require searching through unrelated functions.

### 8.2 Linux MiniLibX keycodes

```c
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_ESC 65307
```

These are the values delivered by the Linux/X11 MiniLibX version used by this repository. No hooks use them yet.

### 8.3 Remembering which keys are held

The shared game state now includes:

```c
typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;
```

Later, a key-press event sets the relevant field to `1`, and key release sets it back to `0`. During each frame, movement code checks these fields.

This is smoother than moving only when the operating system repeats a key event.

> **Evaluation question: why store key states instead of moving only inside a key-press callback?**
>
> Press and release events describe changes, while the render loop describes frames. Storing key states lets every frame apply all currently held keys smoothly and makes simultaneous input easier to handle.

The header also declares `t_ray` and these future entry points:

```c
void	engine_start(t_game *game);
void	free_engine(t_game *game);
```

`engine_start()` returns `void`: fatal initialization failures take the error route, while normal MLX loop termination returns to the caller for final cleanup.

We will introduce the `t_ray` fields with the DDA code that uses them. That is easier than memorizing a large structure before it has a purpose.

---

## 9. Test fixtures: small inputs with obvious results

We created four 4-by-4 XPM textures:

```text
North = red
South = green
West  = blue
East  = orange
```

Each texture has the same asymmetric marker. Later:

- the colors tell us if N/S/E/W selection is swapped;
- the marker tells us if a texture is accidentally mirrored.

We also created four valid `.cub` scenes, one for each spawn direction. The fixture validator checks the XPM structure, texture paths, RGB values, map characters, exactly one expected spawn, and map closure.

Run from the repository root:

```sh
python tests/engine/test_fixtures.py
```

Current result:

```text
All 8 engine fixture files passed.
```

The C development harness has its own Makefile. On a Linux machine with `cc` and `make`, run from the repository root:

```sh
make -C tests/engine
./tests/engine/dev_scene
```

After Batch 1, the expected output on a working graphical Linux session is:

```text
Engine initialization succeeded
```

Current verification status:

- fixture tests: **passed**;
- source 80-column and trailing-whitespace checks: **passed**;
- `git diff --check`: **passed**;
- C compilation and runtime: **not tested on this Windows machine**, because no C compiler or Make is installed;
- Norminette and Valgrind: **not tested locally**;
- MLX behavior: **not part of Batch 0**.

---

## 10. Batch 1: creating the MLX resources

Before this batch, we had scene data but nowhere to display it. Now we create four things in order:

```text
MLX connection
    -> window
        -> frame image
            -> access to the frame's pixel memory
```

Each arrow needs the previous resource. For example, we cannot create an MLX image without first creating the MLX connection.

This also tells us how cleanup must work: if step three fails, steps one and two still need to be released.

### 10.1 A window and an image are different things

The **window** is what the operating system displays. The **frame image** is a memory canvas that we draw into.

Later, one frame will follow this path:

```text
Write pixels into game.frame
             |
             v
mlx_put_image_to_window()
             |
             v
The completed frame appears in the window
```

We use an image rather than putting every pixel directly into the window because building one complete frame and displaying it is much more efficient.

Our `t_img` stores both the MLX image and the information needed to access its memory:

```text
ptr      -> MLX's image handle
addr     -> the first byte of pixel memory
bpp      -> bits per pixel
line_len -> bytes used by one image row
endian   -> byte ordering
width    -> image width in pixels
height   -> image height in pixels
```

Batch 2 uses these fields to draw. Batch 1 only initializes them safely.

### 10.2 The shared error declarations

The real engine should not depend on `tests/engine/dev.h`. Therefore, the shared `cub3d.h` now declares:

```c
void	free_all(t_game *g);
void	exit_error(t_game *g, char *msg);
```

The development harness provides temporary implementations. During integration, Hamdan's real common implementations will replace them.

`src/engine/engine.h` also includes `mlx.h`, giving engine files the official MiniLibX declarations.

### 10.3 `engine_start()` checks the starting state

The current entry point is small:

```c
void	engine_start(t_game *game)
{
	if (!game)
		exit_error(NULL, "Invalid game state");
	if (game->mlx)
		exit_error(game, "Engine initialized twice");
	init_window(game);
	init_frame(game);
}
```

It checks two mistakes before creating anything:

- a null `game` pointer;
- trying to initialize an engine that already has an MLX connection.

Then it initializes the window and frame. Its return type is `void`. On this path, success means it reaches the end normally. A failure calls `exit_error()`, which does not return.

The event loop will be added later, so right now `engine_start()` returns immediately after initialization.

> **Evaluation question: why reject a second initialization when `game->mlx` already exists?**
>
> Creating new resources over the old pointers would lose the only references to the old resources, leaking them. Treating double initialization as an error preserves one clear owner for each resource.

### 10.4 Step one: create the MLX connection

Inside the static helper `init_window()`:

```c
game->mlx = mlx_init();
if (!game->mlx)
	exit_error(game, "MiniLibX initialization failed");
```

`mlx_init()` returns a `void *` handle on success and `NULL` on failure. We store the handle because almost every later MLX call needs it.

A common reason for failure is running without a graphical X11 session or without a valid `DISPLAY` environment variable. That is an environment failure, not something the program should ignore or crash over.

### 10.5 Step two: create the window

Only after `game->mlx` exists do we call:

```c
game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, WIN_TITLE);
if (!game->win)
	exit_error(game, "Window creation failed");
```

`mlx_new_window()` also returns a pointer, with `NULL` meaning failure. Our dimensions come from `WIN_WIDTH` and `WIN_HEIGHT`, and the title comes from `WIN_TITLE`.

If this fails, `game->mlx` still exists. `exit_error()` calls `free_all()`, which reaches `free_engine()` and releases that MLX connection.

> **Evaluation question: what is the difference between `game->mlx` and `game->win`?**
>
> `game->mlx` is the connection/context used to communicate with MiniLibX and X11. `game->win` is one window created through that connection. They are separate resources with separate cleanup calls.

Both initialization helpers are `static`, meaning they are private to `init.c`. Other files only need the public `engine_start()` entry point.

### 10.6 Step three: create the reusable frame image

`init_frame()` starts by taking a pointer to the frame inside `t_game`:

```c
t_img	*frame;

frame = &game->frame;
frame->width = WIN_WIDTH;
frame->height = WIN_HEIGHT;
```

This does not allocate a new `t_img`. `frame` just points to the existing `game->frame`, saving us from repeatedly writing `game->frame.`.

Next:

```c
frame->ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
if (!frame->ptr)
	exit_error(game, "Frame image creation failed");
```

`mlx_new_image()` returns the image handle or `NULL`. If it fails, the MLX connection and window still exist, and common cleanup releases both.

### 10.7 Step four: get access to the image bytes

An MLX image handle is not the same thing as direct access to its pixels. We ask MLX for that access here:

```c
frame->addr = mlx_get_data_addr(frame->ptr, &frame->bpp,
		&frame->line_len, &frame->endian);
if (!frame->addr)
	exit_error(game, "Frame image data is unavailable");
```

The function returns a `char *` pointing to the image data. The other arguments are output parameters: MLX writes useful information into `bpp`, `line_len`, and `endian`.

- `bpp` is **bits**, not bytes, per pixel. Later, bytes per pixel can be calculated as `bpp / 8`.
- `line_len` tells us how many bytes to move to reach the same x position on the next row.
- `endian` describes the byte ordering used for pixel values.

If obtaining the address fails, the frame image itself still exists. This is why cleanup must destroy `frame.ptr`, not merely the window and MLX connection.

> **Evaluation question: why do we need `line_len` instead of assuming `width * bpp / 8`?**
>
> The image's stored row size is MLX's layout information and can include alignment or implementation details. Using the returned `line_len` lets us move through rows according to the actual buffer layout instead of guessing.

### 10.8 Following each failure path

Our initialization order creates these cleanup situations:

```text
mlx_init fails
    -> no MLX resources exist
    -> scene cleanup still runs

window creation fails
    -> MLX connection exists
    -> free_engine destroys the display connection and frees mlx

frame creation fails
    -> MLX connection + window exist
    -> free_engine destroys the window, display connection, and mlx

frame data lookup fails
    -> MLX connection + window + frame image exist
    -> free_engine destroys all three
```

The scene is separate and is freed by `free_all()` in every case.

No special cleanup branch is needed inside each initialization helper. The null/non-null resource pointers tell `free_engine()` what exists.

### 10.9 Destroying one image safely

The real cleanup begins with a private helper:

```c
static void	destroy_image(void *mlx, t_img *img)
{
	if (mlx && img->ptr)
		mlx_destroy_image(mlx, img->ptr);
	img->ptr = NULL;
	img->addr = NULL;
}
```

An image can only be destroyed if both the MLX connection and image handle exist. Afterward, both the handle and pixel-address pointer are cleared.

The function returns `void`. `mlx_destroy_image()` itself returns an `int`, but there is no useful recovery action during shutdown, so we deliberately do not branch on that return value.

### 10.10 `free_engine()` covers the frame and all four textures

```c
if (!game)
	return ;
destroy_image(game->mlx, &game->frame);
i = 0;
while (i < 4)
{
	destroy_image(game->mlx, &game->tex[i]);
	i++;
}
```

Textures are not loaded yet, but their pointers were zeroed with `t_game`. The same cleanup loop will automatically handle partially loaded textures in the texture batch.

A null game pointer simply returns. For a valid game, frame and texture cleanup happens before the MLX connection is destroyed.

### 10.11 Destroy the window, display, and MLX allocation

The final part is:

```c
if (game->mlx && game->win)
	mlx_destroy_window(game->mlx, game->win);
game->win = NULL;
if (game->mlx)
	mlx_destroy_display(game->mlx);
free(game->mlx);
game->mlx = NULL;
```

The order matters:

```text
images -> window -> display connection -> free mlx pointer
```

We cannot ask MLX to destroy an image or window after its display connection has already been destroyed.

`free(NULL)` is safe, so `free(game->mlx)` is harmless when initialization never created it. Finally, `game->mlx = NULL` leaves a known cleaned state.

> **Evaluation question: why call both `mlx_destroy_display()` and `free()` for `game->mlx`?**
>
> They release different things. `mlx_destroy_display()` releases MLX/X11 display-related internals. `free()` releases the MLX context allocation itself. Doing only one would leave the other resource unreleased.

### 10.12 The harness now uses the real engine

The development `main()` now includes:

```c
engine_start(&game);
ft_putendl_fd("Engine initialization succeeded", 1);
free_all(&game);
return (0);
```

The empty `free_engine()` stub has been removed from `dev_stubs.c`. The development Makefile compiles:

```make
$(ROOT)/src/engine/init.c $(ROOT)/src/engine/cleanup.c
```

It also links MiniLibX and its Linux dependencies:

```make
$(LIBFT) $(MLX) -lXext -lX11 -lm
```

There is deliberately no `mlx_loop()` or close hook yet. The harness initializes and immediately cleans up, so the window may only flash or may not become visibly mapped before closing. The success message and memory checks are what matter in this batch.

### 10.13 How to test Batch 1 on Linux

From the repository root, inside a working graphical session:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

Expected output:

```text
Engine initialization succeeded
```

Then check successful initialization and cleanup:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

Also test the expected `mlx_init()` failure by removing `DISPLAY`:

```sh
env -u DISPLAY ./tests/engine/dev_scene
```

Expected error format:

```text
Error
MiniLibX initialization failed
```

The exit status should be nonzero. The no-display error path can also be run under Valgrind.

Window/image allocation failures after a successful MLX connection are harder to force without a fault-injection harness. Until those are actually tested, they are code-reviewed paths—not claimed runtime-tested paths.

Current status on this Windows machine:

- all 8 fixture files: **passed**;
- source 80-column, trailing-whitespace, and brace-balance checks: **passed**;
- `git diff --check`: **passed**;
- C build and graphical execution: **not available**;
- Norminette and Valgrind: **not available**;
- all 20 engine checklist items: still unchecked until their verification requirements are met.

---

## 11. Batch 2: turning the empty image into a frame

At the end of Batch 1, we had an image and a pointer to its memory, but we had not drawn anything. Now we connect screen coordinates to that memory:

```text
A pixel at (x, y)
        |
        v
Calculate its address inside frame.addr
        |
        v
Write the color bytes
        |
        v
Put the completed image in the window
```

We will first draw only two colors: sky blue for the ceiling and gray for the floor. This gives us a simple way to verify the pixel code before walls and textures make the image more complicated.

### 11.1 Finding a pixel in memory

An image is a 2D grid to us, but its memory is one continuous sequence of bytes. We convert `(x, y)` into a byte offset like this:

```c
bytes = img->bpp / 8;
offset = y * img->line_len + x * bytes;
```

- `x * bytes` moves right inside the current row.
- `y * line_len` moves down to the correct row.
- `bpp / 8` converts bits per pixel into bytes per pixel.

For example, if `bpp = 32`, every pixel uses four bytes. If `line_len = 3200`, the pixel at `(4, 2)` starts at:

```text
2 * 3200 + 4 * 4 = 6416
```

So we write its color beginning at `frame.addr + 6416`.

> **Evaluation question: why multiply y by `line_len` but x by `bpp / 8`?**
>
> Moving vertically means jumping to another stored row, whose real byte size is `line_len`. Moving horizontally means jumping one pixel inside that row, whose byte size is `bpp / 8`.

### 11.2 Reject invalid destinations before writing

The private helper `pixel_is_valid()` first checks the image and coordinates:

```c
if (!img || !img->addr)
	return (0);
if (x < 0 || y < 0 || x >= img->width || y >= img->height)
	return (0);
```

This prevents null-pointer access and coordinates outside the logical image.

Then it checks the memory-layout values:

```c
if (img->line_len <= 0 || img->bpp < 8 || img->bpp > 32)
	return (0);
if (img->bpp % 8 != 0)
	return (0);
return (1);
```

Its return value is simple:

- `1`: the image and coordinate can be used;
- `0`: do not write anything.

`img_put_pixel()` uses that result and simply returns on failure:

```c
if (!pixel_is_valid(img, x, y))
	return ;
bytes = img->bpp / 8;
if (x * bytes + bytes > img->line_len)
	return ;
```

The second check also ensures that the requested pixel fits inside the stored row.

`img_put_pixel()` returns `void`. Rejecting an invalid write is a defensive guard, not a configuration error that should terminate the whole program.

### 11.3 Write the color using the image's byte order

Once the destination is valid:

```c
dst = (unsigned char *)img->addr + y * img->line_len + x * bytes;
pixel = (unsigned int)color;
i = 0;
```

`dst` points to the first byte of the requested pixel. `pixel` holds the color as an unsigned value so bit shifting behaves consistently.

The write loop is:

```c
while (i < bytes)
{
	if (img->endian == 0)
		dst[i] = (pixel >> (i * 8)) & 0xFF;
	else
		dst[i] = (pixel >> ((bytes - i - 1) * 8)) & 0xFF;
	i++;
}
```

The `& 0xFF` keeps only the byte we want to store.

For a 32-bit color `0x00112233`, the bytes are:

```text
Little endian: 33 22 11 00
Big endian:    00 11 22 33
```

This is why the initialization batch saved `endian` instead of ignoring it.

> **Evaluation question: why not always write an `unsigned int` directly into `addr`?**
>
> A direct four-byte write assumes 32-bit pixels and suitable alignment. Writing through bytes lets the helper honor the actual `bpp` and `endian` values and avoids making that extra assumption.

### 11.4 Fill a range of rows

The background drawer uses a small helper. Its outer loop chooses rows, and its inner loop crosses the row:

```c
y = start;
while (y < end)
{
	x = 0;
	while (x < frame->width)
	{
		img_put_pixel(frame, x, y, color);
		x++;
	}
	y++;
}
```

`start` is included, but `end` is excluded. For example, rows `0` through `299` are drawn when `start = 0` and `end = 300`.

Every pixel goes through the same guarded pixel writer, so all background drawing uses one consistent memory-access rule.

### 11.5 Ceiling above, floor below

Now the scene colors finally become visible:

```c
split = game->frame.height / 2;
fill_rows(&game->frame, 0, split, game->scene.ceil_color);
fill_rows(&game->frame, split, game->frame.height,
	game->scene.floor_color);
```

For our 600-pixel-high image:

```text
Rows   0..299 -> ceiling color
Rows 300..599 -> floor color
```

Because the second half starts exactly where the first half ends, no row is drawn twice or skipped. If the height were odd, the floor would receive the remaining row.

The values still come from the temporary development scene. Later, the real parser's `F` and `C` values will flow through these same two lines without changing the renderer.

### 11.6 Draw into the image, then display the image

The public render callback is `render_frame()`:

```c
if (!game || !game->mlx || !game->win || !game->frame.ptr)
	return (0);
draw_background(game);
mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
return (0);
```

The order is important:

```text
Change frame memory first
          |
          v
Ask MLX to display that frame second
```

Putting the image first and changing its pixels afterward would make the visible update less clear and could show an old frame.

`render_frame()` returns an `int` because MLX loop callbacks use that function shape. It currently returns `0` after each callback. `mlx_put_image_to_window()` also returns an `int`, but there is no separate recovery path we can usefully perform here, so its return value is not branched on.

> **Evaluation question: does `img_put_pixel()` display a pixel immediately?**
>
> No. It only changes the frame image's memory. `mlx_put_image_to_window()` is the separate step that presents the completed image in the window.

### 11.7 Keep the test window open, and close it with ESC

To make drawing testable, the development harness now starts the MLX loop. It has a temporary development-only key callback:

```c
static int	dev_close_on_esc(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		mlx_loop_end(game->mlx);
	return (0);
}
```

`mlx_loop_end()` asks the MLX loop to stop. It does not free anything by itself.

The harness registers the callbacks and enters the loop:

```c
mlx_key_hook(game.win, dev_close_on_esc, &game);
mlx_loop_hook(game.mlx, render_frame, &game);
mlx_loop(game.mlx);
free_all(&game);
return (0);
```

The full normal-exit flow is now:

```text
Press ESC
   -> dev_close_on_esc()
   -> mlx_loop_end()
   -> mlx_loop() returns
   -> free_all()
   -> main returns 0
```

This ESC callback belongs to the test harness. The final engine hook batch will organize ESC, red-cross, focus, and key press/release behavior together. **Do not click the red cross during this development test and assume its cleanup is implemented; use ESC for now.**

> **Evaluation question: why not call `exit(0)` directly inside the ESC callback?**
>
> Returning from the loop and then cleaning up in `main` gives normal shutdown one obvious route. Calling `exit()` before `free_all()` would skip cleanup unless the callback duplicated that logic.

### 11.8 The standalone pixel tests

`tests/engine/test_pixels.c` tests the pixel helper without needing a window or raycaster.

The 32-bit test uses a tiny two-by-two image with `line_len = 12`. Two pixels need only eight bytes, leaving four bytes of row padding. Writing at `(1, 1)` must therefore use offset:

```text
1 * 12 + 1 * 4 = 16
```

A wrong formula based on `width * 4` would use offset `12`, and the test would fail.

The test checks both little-endian and big-endian byte order. The bounds test also fills a buffer with a sentinel value, attempts negative and out-of-range writes, and verifies that none of the bytes changed. Null image and null data pointers are included.

On Linux, run the non-graphical tests from the repository root:

```sh
make -C tests/engine test
```

Expected output:

```text
All pixel tests passed
```

Build and run the graphical development scene:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

Expected console output:

```text
Rendering test scene: press ESC to close
```

The window should show sky blue on the top half and gray on the bottom half. Press ESC, then check for leaks:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

Valgrind will wait while the window is open; press ESC so shutdown can complete.

Current local verification remains limited to fixture checks and static source checks because this Windows machine has no compiler, Linux/X11 session, Norminette, or Valgrind. The new tests are provided but are **not claimed as executed here**.

---

## 12. Batch 3: turning the spawn into a camera

The background still looks the same in every direction because we have not cast any rays. Before we can do that, the player needs three connected things:

```text
Where am I?             -> position
Which way am I facing?  -> direction
How wide can I see?     -> camera plane
```

All three come from the parser's four spawn values:

```c
spawn_x;
spawn_y;
spawn_dir;
```

### 12.1 Position: use the center of the tile

The spawn coordinate is a tile index, not an exact position inside that tile. Our development spawn is `(4, 2)`.

That tile covers:

```text
x from 4.0 to 5.0
y from 2.0 to 3.0
```

Its center is therefore:

```c
player->pos_x = game->scene.spawn_x + 0.5;
player->pos_y = game->scene.spawn_y + 0.5;
```

For our map, the result is `(4.5, 2.5)`.

Starting at the center gives the player equal space to every side of the tile. Starting exactly at `(4, 2)` would put the camera on a grid boundary, which makes the first DDA step and movement near walls less intuitive.

> **Evaluation question: is `0.5` a movement speed?**
>
> No. Here it means half a map tile. It converts the spawn tile's top-left corner into the tile-center position.

### 12.2 Direction: one small step forward

The direction vector describes where forward is. Its length is `1`, so adding it to the position would move one map unit forward.

With x going right and y going down:

```text
North = up    = ( 0, -1)
South = down  = ( 0,  1)
West  = left  = (-1,  0)
East  = right = ( 1,  0)
```

For example, a north-facing player at `(4.5, 2.5)` who moves forward by `0.05` would move to `(4.5, 2.45)`.

### 12.3 Camera plane: what is to the player's right?

The camera plane is perpendicular to the direction. It lets us create rays for the left and right edges of the screen instead of having only one forward ray.

The complete table used by our code is:

| Spawn | Direction `(dir_x, dir_y)` | Plane `(plane_x, plane_y)` | Plane points to player's right |
|---|---|---|---|
| N | `(0, -1)` | `(0.66, 0)` | East |
| S | `(0, 1)` | `(-0.66, 0)` | West |
| W | `(-1, 0)` | `(0, -0.66)` | North |
| E | `(1, 0)` | `(0, 0.66)` | South |

Notice that the plane is not always positive. When the player turns around, their right side changes too.

The direction length is `1`, while the plane length is `0.66`. With a unit direction, that produces a field of view of roughly 67 degrees. The plane is deliberately not normalized to length `1`, because its length controls how wide the view is.

Two vectors are perpendicular when their dot product is zero:

```text
dir_x * plane_x + dir_y * plane_y = 0
```

For north:

```text
0 * 0.66 + (-1) * 0 = 0
```

> **Evaluation question: why does a south-facing player have a negative x camera plane?**
>
> Facing south means looking down the map. The player's right hand then points west, which is negative x. The plane must rotate with the direction; keeping it fixed would reverse or distort the view.

### 12.4 Convert the spawn letter into an array index

The private helper `spawn_index()` connects the character to the existing N/S/W/E indexes:

```c
if (spawn == 'N')
	return (NORTH);
if (spawn == 'S')
	return (SOUTH);
if (spawn == 'W')
	return (WEST);
if (spawn == 'E')
	return (EAST);
return (-1);
```

The valid return values are `0`, `1`, `2`, and `3`. An unknown character returns `-1`, which tells the caller to reject the spawn.

No memory is allocated here.

### 12.5 Store the direction and plane together

`set_view()` contains two small lookup arrays in N/S/W/E order:

```c
const double	directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
const double	planes[4][2] = {{CAMERA_PLANE, 0},
	{-CAMERA_PLANE, 0}, {0, -CAMERA_PLANE}, {0, CAMERA_PLANE}};
```

Each row has two doubles: one x value and one y value. The same index selects matching direction and plane rows:

```c
player->dir_x = directions[index][0];
player->dir_y = directions[index][1];
player->plane_x = planes[index][0];
player->plane_y = planes[index][1];
```

These arrays are local and require no heap allocation or cleanup. Keeping direction and plane in matching rows also prevents us from setting one and forgetting the other.

### 12.6 `init_player()` validates before changing the player

The public function starts with:

```c
if (!game)
	return (0);
index = spawn_index(game->scene.spawn_dir);
if (index < 0)
	return (0);
```

This gives us two immediate failure results:

- null `game`: return `0`;
- unknown spawn direction: return `0`.

Only a valid spawn reaches the state changes:

```c
player = &game->player;
set_view(player, index);
player->pos_x = game->scene.spawn_x + 0.5;
player->pos_y = game->scene.spawn_y + 0.5;
return (1);
```

So `init_player()` returns `1` only after the complete position, direction, and plane have been set. It returns `0` on invalid input. It allocates nothing, so there is no player-specific memory to free.

### 12.7 Startup rejects a bad spawn before creating MLX resources

`engine_start()` now includes:

```c
if (!init_player(game))
	exit_error(game, "Invalid player spawn direction");
init_window(game);
init_frame(game);
```

The order gives us a clean failure path:

```text
Invalid spawn
   -> init_player returns 0
   -> exit_error
   -> free the scene
   -> no MLX connection/window/image was ever created
```

For a valid spawn, startup continues exactly as before.

> **Evaluation question: why initialize the player before calling `mlx_init()`?**
>
> Player validation needs only scene data and can reject invalid input immediately. Doing it first avoids creating graphical resources when the camera state is already known to be invalid.

### 12.8 What the player tests check

`tests/engine/test_player.c` calls the real `init_player()` for N, S, W, and E. For each one it checks:

- position is `(4.5, 2.5)`;
- direction exactly matches the expected vector;
- camera plane exactly matches the expected vector;
- direction length squared is `1`;
- direction/plane dot product is `0`.

It also checks that spawn letter `X` returns failure without changing the zeroed position and that `init_player(NULL)` returns `0`.

The tests do not open a window. On Linux, the complete non-graphical test command is still:

```sh
make -C tests/engine test
```

Expected output is now:

```text
All pixel tests passed
All player initialization tests passed
```

As with the previous batch, these tests have been added but **not executed on this Windows machine** because no C compiler is installed. Source formatting and fixture checks are still run locally, but they are not a substitute for compiling the tests.

---

## 13. Batch 4: casting rays and drawing walls

Now the camera can finally look into the map. For every screen column, we follow this path:

```text
Make one ray
   -> Walk through the grid until a wall
   -> Measure the wall's perpendicular distance
   -> Convert distance into wall height
   -> Draw that screen column
```

The walls temporarily use solid colors. That keeps geometry problems separate from texture-loading problems.

### 13.1 Turn a screen column into a ray direction

First, the screen column becomes a position on the camera plane:

```c
ray->camera_x = 2.0 * x / game->frame.width - 1.0;
```

For an 800-pixel-wide screen:

```text
x = 0   -> camera_x = -1    -> left edge
x = 400 -> camera_x =  0    -> center
x = 799 -> camera_x close to 1 -> right edge
```

Then we combine the player's forward direction with that camera-plane position:

```c
ray->dir_x = player->dir_x + player->plane_x * ray->camera_x;
ray->dir_y = player->dir_y + player->plane_y * ray->camera_x;
```

For a north-facing player:

```text
player direction = (0, -1)
camera plane     = (0.66, 0)

Center ray: (0, -1) + 0 * (0.66, 0)    = (0, -1)
Left ray:   (0, -1) + (-1) * (0.66, 0) = (-0.66, -1)
```

The center ray looks straight north. The left ray leans west. Other columns create the rays between them.

### 13.2 Start in the player's current map cell

The player's position is a double, such as `(4.5, 2.5)`. The map uses integer cell indexes:

```c
ray->map_x = (int)player->pos_x;
ray->map_y = (int)player->pos_y;
```

For valid positive map positions, this selects the containing cell: `(4, 2)`.

The ray still needs its exact fractional position inside that cell. That remains in `player->pos_x` and `player->pos_y` for the distance formulas.

### 13.3 Delta distance: crossing one whole grid interval

Next, we calculate how far the ray must travel to cross from one vertical grid line to the next, and from one horizontal grid line to the next:

```c
if (ray->dir_x == 0.0)
	ray->delta_x = 1e30;
else
	ray->delta_x = fabs(1.0 / ray->dir_x);
```

The y version uses the same pattern with `dir_y` and `delta_y`.

A perfectly vertical ray has `dir_x = 0`; it will never cross a new vertical grid line. Instead of dividing by zero, we give `delta_x` a huge value so the x side effectively never wins the next-step comparison.

For a center north ray:

```text
direction = (0, -1)
delta_x   = 1e30
delta_y   = 1
```

Crossing one full map row takes one ray-distance unit.

> **Evaluation question: why use a large value when a ray component is zero?**
>
> A zero component means that axis will never be crossed. A huge delta makes that axis lose the “which boundary is nearest?” comparison without performing `1.0 / 0.0`.

### 13.4 Side distance: reaching the first grid line

Delta distance describes crossings **after the first one**. At the start, the player is somewhere inside a tile, so the first boundary is usually closer than a full delta.

For x, the initial direction-dependent calculation is:

```c
if (ray->dir_x < 0.0)
{
	ray->step_x = -1;
	ray->side_x = (p->pos_x - ray->map_x) * ray->delta_x;
}
else
{
	ray->step_x = 1;
	ray->side_x = (ray->map_x + 1.0 - p->pos_x) * ray->delta_x;
}
```

- Looking left means the next vertical boundary is the tile's left edge.
- Looking right means it is the tile's right edge.
- `step_x` records which way to change the map cell after crossing.

The y calculation follows the same idea.

For our north-facing center ray at `(4.5, 2.5)`:

```text
Current row = 2
Next horizontal boundary = y = 2
Distance to it = 2.5 - 2 = 0.5
Initial side_y = 0.5
Initial side_x is huge
```

### 13.5 DDA: advance to whichever boundary is nearer

The core step is now only a comparison:

```c
if (ray->side_x < ray->side_y)
{
	ray->side_x += ray->delta_x;
	ray->map_x += ray->step_x;
	ray->side = 0;
}
else
{
	ray->side_y += ray->delta_y;
	ray->map_y += ray->step_y;
	ray->side = 1;
}
```

If the next x boundary is nearer, we cross it and enter the next x cell. Otherwise, we cross the y boundary.

After crossing, we increase that axis's side distance by its delta, preparing it for the following comparison.

`side` remembers the last crossing:

- `side = 0`: vertical wall face, crossed an x grid line;
- `side = 1`: horizontal wall face, crossed a y grid line.

For the north center ray, the sequence is:

```text
Start in (4, 2)
side_y is nearer -> enter (4, 1), which is empty
side_y is nearer -> enter (4, 0), which is a wall
Stop
```

> **Evaluation question: why do we update side distance before checking the new cell?**
>
> The side distance tracks the boundary we just crossed. Adding delta moves it to the next boundary on that axis, so it is ready for the following DDA comparison. The stored value can also be used to recover the hit distance afterward.

### 13.6 Stop safely on a wall or invalid map access

After every step, `find_wall()` checks the map coordinates before reading the grid:

```c
if (ray->map_x < 0 || ray->map_y < 0
	|| ray->map_x >= game->scene.map.width
	|| ray->map_y >= game->scene.map.height
	|| !game->scene.map.grid[ray->map_y])
	return (0);
```

Only after that do we read:

```c
cell = game->scene.map.grid[ray->map_y][ray->map_x];
if (cell == '1')
	return (1);
```

`0` and spawn letters are walkable. Spaces, unknown characters, and out-of-bounds movement return `0` instead of looping forever or reading invalid memory.

The parser should reject invalid maps before the engine runs. These checks are a defensive second layer, not a replacement for map validation. Once integration exists, the parser's padded-row contract will also guarantee that indexing up to `map.width` is valid for every row.

### 13.7 `cast_ray()` reports whether it found a usable wall

The public function connects the pieces:

```c
setup_ray(game, x, ray);
if (ray->dir_x == 0.0 && ray->dir_y == 0.0)
	return (0);
set_steps(game, ray);
if (!find_wall(game, ray))
	return (0);
```

Its return values are:

- `1`: a wall was found and a positive distance was stored;
- `0`: invalid input, no wall, invalid map access, or an unusable distance.

It allocates nothing. The caller owns the `t_ray` storage.

### 13.8 Recover the perpendicular hit distance

After an x-side hit:

```c
ray->perp_dist = ray->side_x - ray->delta_x;
```

After a y-side hit, it uses `side_y - delta_y`.

Why subtract one delta? The stored side distance was advanced to the boundary that produced the hit. Subtracting the last delta gives the distance from the starting position to that hit boundary.

For our north center ray:

```text
Initial side_y = 0.5
Enter row 1: side_y = 1.5
Enter row 0: side_y = 2.5
Hit distance = 2.5 - delta_y = 2.5 - 1 = 1.5
```

That matches the map directly: the player is at y `2.5`, and the north wall begins at y `1.0`, so the distance is `1.5`.

This is **perpendicular** wall distance for the camera projection, not the slanted Euclidean length of a side ray. Using slanted ray length for edge columns would make straight walls look curved—the fisheye effect.

> **Evaluation question: why is there no `sqrt()` in the final wall-distance calculation?**
>
> DDA already tracks the ray parameter to each crossed grid boundary. The side/delta difference gives the projected distance needed by this camera model directly, so a separate Euclidean length calculation is unnecessary and would produce the wrong projection for edge rays.

### 13.9 Convert distance into a wall slice

Projection starts with:

```c
projected = screen_height / distance;
ray->line_height = (int)projected;
```

A larger distance gives a smaller wall. A smaller distance gives a taller wall.

The slice is centered around the screen horizon:

```c
ray->draw_start = screen_height / 2 - ray->line_height / 2;
ray->draw_end = screen_height / 2 + ray->line_height / 2;
```

For a 600-pixel-high screen and distance `1.5`:

```text
line_height = 600 / 1.5 = 400
draw_start  = 300 - 200 = 100
draw_end    = 300 + 200 = 500
```

The east/west center rays in our map hit at `3.5`, so their line height is `(int)(600 / 3.5) = 171`.

Very close walls could project beyond the window. We limit tiny distances before dividing and clamp the final drawing range:

```c
if (!(distance > 0.0001))
	distance = 0.0001;
...
if (ray->draw_start < 0)
	ray->draw_start = 0;
if (ray->draw_end >= screen_height)
	ray->draw_end = screen_height - 1;
```

The actual pixel writer still performs its own bounds checks, but correct drawing limits avoid enormous unnecessary loops and keep the projection valid.

### 13.10 Decide which wall face the camera sees

The temporary colors already use the same direction logic that textures will use:

| Last crossing | Ray movement | Visible wall face |
|---|---|---|
| x side | `dir_x > 0` | WEST |
| x side | `dir_x < 0` | EAST |
| y side | `dir_y > 0` | NORTH |
| y side | `dir_y < 0` | SOUTH |

Why does moving east show the WEST face? Imagine standing west of a wall and looking east at it. The side facing you is its west side.

Our temporary colors match the test textures:

```text
NORTH = red
SOUTH = green
WEST  = blue
EAST  = orange
```

> **Evaluation question: a north-facing player hits the map's top wall. Why is that the SOUTH texture?**
>
> The player is south of that wall and looks north at its south-facing surface. Texture selection describes the face pointing toward the viewer, not the direction the player is looking.

### 13.11 The render loop now draws all 800 columns

For each x coordinate, `render_frame()` does:

```c
if (cast_ray(game, x, &ray))
{
	project_wall(&ray, game->frame.height);
	draw_column(&game->frame, x, &ray);
}
```

`draw_column()` writes from `draw_start` through `draw_end` using the temporary side color. The background was already drawn, so ceiling and floor remain visible above and below the wall slice.

Only after every column is processed does the renderer call:

```c
mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
```

If a ray returns `0`, that column keeps its background color. Valid enclosed maps should not take this fallback path.

### 13.12 What the DDA tests check

`tests/engine/test_raycast.c` uses the same small map and checks hand-calculated center rays:

| Spawn | Expected visible face | Expected distance |
|---|---|---|
| N | SOUTH | `1.5` |
| S | NORTH | `1.5` |
| W | EAST | `3.5` |
| E | WEST | `3.5` |

An additional angled-ray case casts the north-facing left-edge ray. It must hit cell `(3, 0)` with perpendicular distance `1.5`; its slanted travel is longer, but the projected wall distance must remain consistent with the center ray. This directly checks the anti-fisheye behavior.

The test also checks the expected line heights and drawing positions, invalid arguments, a map with no wall that must return `0`, and a very small distance whose drawing limits must clamp to the window.

On Linux, run all non-graphical tests:

```sh
make -C tests/engine test
```

Expected output:

```text
All pixel tests passed
All player initialization tests passed
All raycasting tests passed
```

Then run the graphical development scene:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

You should see colored wall columns over the ceiling/floor background. Use ESC for the development exit. As before, these C tests and graphical checks are not executable on the current Windows machine, so they are documented but not claimed as locally passed.

---

## 14. Batch 5: replacing wall colors with XPM textures

Batch 4 found the wall face and its screen height. Batch 5 answers two new questions:

```text
Which vertical line of the texture should this screen column show?
Which texture pixel should each screen row inside the wall show?
```

Before sampling can happen, all four XPM files must become MLX images.

### 14.1 Load the four textures through the same array

The scene paths and engine texture images use matching indexes:

```text
scene.tex_path[NORTH] -> game.tex[NORTH]
scene.tex_path[SOUTH] -> game.tex[SOUTH]
scene.tex_path[WEST]  -> game.tex[WEST]
scene.tex_path[EAST]  -> game.tex[EAST]
```

`init_textures()` simply loops from `0` to `3` and calls the same loader for each direction. No direction needs a separate loading algorithm.

`engine_start()` now initializes in this order:

```text
player -> MLX/window -> frame -> four textures
```

If texture loading fails, the player needs no cleanup, while the MLX resources and scene are released through the existing common error path.

### 14.2 Load one XPM and check every result

The loader first rejects a missing path:

```c
if (!game->scene.tex_path[index])
	exit_error(game, "Texture path is missing");
```

Then it asks MLX to create an image:

```c
tex->ptr = mlx_xpm_file_to_image(game->mlx, game->scene.tex_path[index],
		&tex->width, &tex->height);
if (!tex->ptr)
	exit_error(game, "Texture image creation failed");
```

`mlx_xpm_file_to_image()` returns an image pointer on success and `NULL` on failure. It also writes the loaded dimensions into `tex->width` and `tex->height`.

Next, we obtain its pixel memory just as we did for the frame:

```c
tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp,
		&tex->line_len, &tex->endian);
if (!tex->addr)
	exit_error(game, "Texture image data is unavailable");
```

Finally, the loader rejects invalid dimensions, unsupported pixel formats, and impossible row sizes. We currently accept the normal 24-bit and 32-bit texture layouts.

`init_textures()` and its helper return `void`. Success means all four images are ready; failure goes through `exit_error()` and does not return to the caller.

### 14.3 Why partial texture failure is already safe

Suppose NORTH, SOUTH, and WEST load successfully, but EAST fails:

```text
frame.ptr       exists
tex[NORTH].ptr  exists
tex[SOUTH].ptr  exists
tex[WEST].ptr   exists
tex[EAST].ptr   is NULL
```

`exit_error()` reaches `free_engine()`. Its cleanup loop already checks every image pointer before calling `mlx_destroy_image()`, so it destroys exactly the images that exist.

The window, display, MLX pointer, scene strings, and map are cleaned through their existing owners. The loader does not need a special “delete the previous three textures” block.

> **Evaluation question: why is there no separate cleanup code for failure on texture 0, 1, 2, or 3?**
>
> Every successful load is immediately stored in `game->tex`, and all unused pointers began as null. One cleanup loop can therefore handle every partial-loading stage without knowing which index failed.

### 14.4 Reading a texture pixel reverses the byte packing

`texture_pixel()` uses the same address formula and layout checks as the frame writer:

```c
src = (const unsigned char *)img->addr
	+ y * img->line_len + x * bytes;
```

It then reconstructs an integer from the stored bytes:

```c
if (img->endian == 0)
	color |= (unsigned int)src[i] << (i * 8);
else
	color |= (unsigned int)src[i] << ((bytes - i - 1) * 8);
```

Finally:

```c
return ((int)(color & 0x00FFFFFF));
```

The mask keeps RGB and ignores any fourth alpha/padding byte. This gives our frame writer the same `0x00RRGGBB` color form regardless of whether the source was little-endian or big-endian.

On invalid input, `texture_pixel()` returns `0`, which is a safe black fallback. Normal rendering only samples validated textures and clamped coordinates.

> **Evaluation question: why not copy four bytes directly from a texture into the frame?**
>
> The texture and frame are related but separate images. Reconstructing a color and writing it through our pixel helper respects both images' layouts and keeps RGB extraction consistent.

### 14.5 `wall_x`: where along the wall did the ray land?

DDA tells us which cell was hit, but a texture also needs the exact hit position along that wall.

For an x-side crossing, y varies along the wall:

```c
ray->wall_x = player->pos_y + ray->perp_dist * ray->dir_y;
```

For a y-side crossing, x varies along the wall:

```c
ray->wall_x = player->pos_x + ray->perp_dist * ray->dir_x;
```

Then we keep only the fractional part:

```c
ray->wall_x -= floor(ray->wall_x);
```

This turns a map-space hit position into a value from `0.0` up to but not including `1.0` along the wall face.

For example, `wall_x = 0.25` means the ray hit one quarter of the way across that wall tile.

### 14.6 Convert `wall_x` into a texture column

The horizontal texture coordinate is:

```c
ray->tex_x = (int)(ray->wall_x * tex->width);
```

With a 64-pixel-wide texture and `wall_x = 0.25`, the initial texture column is `16`.

Depending on the wall orientation, we reverse it:

```c
if ((ray->side == 0 && ray->dir_x > 0.0)
	|| (ray->side == 1 && ray->dir_y < 0.0))
	ray->tex_x = tex->width - ray->tex_x - 1;
```

Without this reversal, some faces would show the texture mirrored compared with the others. The final value is kept inside `0..tex->width - 1`.

Our asymmetric fixture marker makes mirroring visible during graphical testing.

> **Evaluation question: what is the difference between `wall_x` and `tex_x`?**
>
> `wall_x` is a fractional position across the map wall, normally in `[0, 1)`. `tex_x` is the corresponding integer pixel column inside the texture image.

### 14.7 Step through the texture vertically

One screen wall slice can be taller or shorter than the source texture. We scale the texture with:

```c
step = (double)tex->height / ray->line_height;
```

- A tall wall uses small steps, so neighboring screen rows often reuse a texture row.
- A short wall uses larger steps, skipping through the source more quickly.

The starting texture position is:

```c
pos = (ray->draw_start - game->frame.height / 2.0
		+ ray->line_height / 2.0) * step;
```

The expression reconstructs the wall's unclamped start relative to the screen center. This matters when a wall is taller than the window.

Imagine a wall that begins 200 pixels above the visible screen. If we start at texture row zero simply because `draw_start` was clamped to zero, we incorrectly show the top of the texture. The formula instead skips the texture rows hidden above the window.

Each screen row then does:

```c
tex_y = (int)pos;
...
img_put_pixel(&game->frame, x, y,
	texture_pixel(tex, ray->tex_x, tex_y));
pos += step;
y++;
```

`tex_y` is clamped to the texture's valid range as a final defense against floating-point edge cases.

### 14.8 The renderer now calls one wall-texture function

After casting and projection, the renderer calls:

```c
draw_wall(game, x, &ray);
```

`draw_wall()` selects the image with `ray_wall_side()`, computes `wall_x` and `tex_x`, and draws the complete textured column. The temporary solid-color function has been removed from the active renderer.

No new heap allocation happens while rendering frames. The four MLX texture images are loaded once during startup and reused until shutdown.

### 14.9 Off-screen texture tests

`tests/engine/test_texture.c` checks pixel reading and wall sampling without opening a window.

The pixel-reading test uses known little-endian and big-endian bytes and expects the same RGB integer from both.

The wall-sampling test uses a two-by-two texture and a one-pixel-wide, four-row frame. The ray setup selects the right texture column after flipping. The expected frame is:

```text
top-right color
top-right color
bottom-right color
bottom-right color
```

The test runs with line heights `4` and `8`. The second wall is taller than the frame, so its starting texture position must account for hidden rows rather than restarting at the top of the texture.

On Linux, all non-graphical tests now run with:

```sh
make -C tests/engine test
```

Expected output:

```text
All pixel tests passed
All player initialization tests passed
All raycasting tests passed
All texture tests passed
```

### 14.10 Force texture-loading failures on purpose

The development binary accepts an optional index from `0` to `3`:

```sh
./tests/engine/dev_scene 0
./tests/engine/dev_scene 1
./tests/engine/dev_scene 2
./tests/engine/dev_scene 3
```

For example, argument `3` replaces the EAST path with a nonexistent file. NORTH, SOUTH, and WEST load first, then EAST fails.

Expected error format:

```text
Error
Texture image creation failed
```

The exit status must be nonzero. To inspect the most useful partial-loading case:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene 3
```

Repeat for the other indexes and for a normal ESC exit. This argument belongs only to the development harness and will not become the final cub3D command-line interface.

The texture-loading tests and graphical checks still need a Linux/X11 environment. They have not been executed on the current Windows machine, so no runtime success is being claimed here.

---

## 15. Batch 6: moving and rotating the camera

We now connect three things that were previously separate:

```text
Keyboard events change game.keys
          |
          v
Each frame updates the player from those keys
          |
          v
Raycasting uses the new position/direction automatically
```

The renderer does not need to know which key was pressed. It only needs the final player state.

### 15.1 Press and release are two different events

A key press sets a field to `1`; release sets it back to `0`:

```c
if (keycode == KEY_W)
	keys->w = state;
else if (keycode == KEY_A)
	keys->a = state;
```

The same helper handles the other movement and arrow keys.

The development window now registers generic MLX hooks:

```c
mlx_hook(game.win, EVENT_KEY_PRESS, MASK_KEY_PRESS, key_press, &game);
mlx_hook(game.win, EVENT_KEY_RELEASE, MASK_KEY_RELEASE,
	key_release, &game);
```

The event numbers and masks are defined in `engine.h` for this Linux/X11 MiniLibX version. Both callbacks return `0` after handling the event.

Using press/release state lets the frame update continue while a key is held instead of depending entirely on operating-system key repeat.

### 15.2 ESC now follows the real engine callback

`key_press()` handles ESC separately:

```c
if (keycode == KEY_ESC)
{
	if (game->mlx)
		mlx_loop_end(game->mlx);
	return (0);
}
```

The old development-only ESC callback has been removed. ESC still leaves the MLX loop, after which `main()` calls `free_all()` and returns success.

Red-cross and focus-loss handling are intentionally left for Batch 7.

### 15.3 Every rendered frame updates the player first

`render_frame()` now begins with:

```c
update_player(game);
draw_background(game);
```

`update_player()` calls movement and rotation:

```c
move_player(game);
rotate_player(game);
```

Because this happens before rays are cast, the current frame uses the updated camera. All player update functions return `void`; held-key state is simply read, and invalid movements are rejected without turning normal gameplay into a fatal error.

### 15.4 Build one combined movement vector

We first compress opposing keys into two numbers:

```c
forward = k->w - k->s;
strafe = k->d - k->a;
```

The results are:

```text
W alone       -> forward = 1
S alone       -> forward = -1
W + S         -> forward = 0
D alone       -> strafe = 1
A alone       -> strafe = -1
D + A         -> strafe = 0
```

The movement vector is then:

```c
move[0] = forward * p->dir_x - strafe * p->dir_y;
move[1] = forward * p->dir_y + strafe * p->dir_x;
```

The rightward unit vector is `(-dir_y, dir_x)`. For a north-facing player, direction `(0, -1)` gives right `(1, 0)`.

This formula gives us:

- W/S along the viewing direction;
- D along the right perpendicular;
- A along the left perpendicular;
- combined vectors for diagonal input.

Using the direction-derived unit perpendicular avoids making strafe speed depend on the camera plane's `0.66` length.

> **Evaluation question: why not move directly with `plane_x` and `plane_y` for strafing?**
>
> The plane determines field of view and has length `0.66`, not `1`. Using it directly would make strafe speed change when FOV changes. The perpendicular derived from the unit direction gives a consistent movement unit.

### 15.5 Normalize diagonal speed

Without normalization, W+D would combine two full components and move faster diagonally than in a straight line.

We calculate:

```c
length = sqrt(move[0] * move[0] + move[1] * move[1]);
if (length == 0.0)
	return ;
```

Then scale the combined vector to `MOVE_SPEED`:

```c
move_with_collisions(game, move[0] / length * MOVE_SPEED,
	move[1] / length * MOVE_SPEED);
```

If W and S cancel, length is zero and nothing moves. If input is diagonal, the final distance for that frame is still `MOVE_SPEED`, not approximately `1.41 * MOVE_SPEED`.

The current speed is per rendered frame, not time-based. `MOVE_SPEED` is centralized so it is easy to adjust during evaluation.

### 15.6 Check a small player area, not only the center point

If we checked only the player's center, the center could remain outside a wall while the camera got extremely close to its edge. We use `PLAYER_RADIUS = 0.2` and check four corners around the proposed position:

```c
walkable(map, x - PLAYER_RADIUS, y - PLAYER_RADIUS);
walkable(map, x + PLAYER_RADIUS, y - PLAYER_RADIUS);
walkable(map, x - PLAYER_RADIUS, y + PLAYER_RADIUS);
walkable(map, x + PLAYER_RADIUS, y + PLAYER_RADIUS);
```

All four positions must be inside walkable map cells. Walls, spaces, unknown characters, null rows, and out-of-bounds coordinates are rejected.

This creates a small safety gap around the camera and prevents it from entering a wall or leaving the map.

The subject lists wall collisions among possible bonuses, while our existing engine plan explicitly requires movement never to leave the map. This code satisfies that movement-safety requirement; we are not claiming that this alone is a complete separately submitted bonus package.

### 15.7 Separate x and y checks allow wall sliding

Movement tries the x position first:

```c
if (can_stand(&game->scene.map, new_x, player->pos_y))
	player->pos_x = new_x;
```

Then it tries y using the possibly updated x:

```c
if (can_stand(&game->scene.map, player->pos_x, new_y))
	player->pos_y = new_y;
```

If diagonal input approaches a horizontal wall, y may be rejected while x remains valid. The player then slides along the wall instead of freezing completely.

No positions or map cells are allocated during movement, so there is nothing new to free.

> **Evaluation question: why not require the complete diagonal destination to be valid in one check?**
>
> One combined check would reject both components whenever either was blocked. Independent axis checks preserve the valid component, producing natural wall sliding while still rejecting the unsafe component.

### 15.8 Rotate direction and camera plane together

Left and right input becomes one angle:

```c
angle = 0.0;
if (game->keys.left)
	angle -= ROT_SPEED;
if (game->keys.right)
	angle += ROT_SPEED;
```

Holding both arrows cancels rotation. Otherwise, we calculate cosine and sine once and rotate both vectors.

For each vector, the formula is:

```c
old_x = *x;
*x = *x * cos_a - *y * sin_a;
*y = old_x * sin_a + *y * cos_a;
```

`old_x` is essential. If we overwrote x and then used the new x to calculate y, the two coordinates would use different versions of the vector.

For a north-facing player, positive rotation changes direction `(0, -1)` toward positive x, which is east. Therefore, the right arrow turns right as expected.

The camera plane undergoes exactly the same rotation. Otherwise, direction and plane would stop being perpendicular and the view would become skewed.

> **Evaluation question: why do we rotate the camera plane if the player direction is already correct?**
>
> Rays are built from both direction and plane. Rotating only direction would move the center of the view but leave its left/right spread in the old orientation, distorting the image.

### 15.9 What the movement and rotation tests check

The non-graphical tests now cover:

- W followed by D for all N/S/W/E orientations;
- diagonal direction and normalized travel distance;
- opposing W+S input producing no movement;
- repeated forward movement into a wall without crossing the safety radius;
- diagonal movement that keeps the valid x component for wall sliding;
- right rotation from north toward east;
- direction length and direction/plane perpendicularity after rotation;
- rotating right then left returning to the original direction within floating-point tolerance.

Run everything on Linux:

```sh
make -C tests/engine test
```

Expected output:

```text
All pixel tests passed
All player and rotation tests passed
All raycasting tests passed
All texture tests passed
All movement tests passed
```

For the graphical test:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

Test W/A/S/D, both arrows, simultaneous keys, wall approaches, corners, and ESC. Focus loss and red-cross shutdown still belong to Batch 7, so they are not yet claimed as complete.

The C tests and interactive checks have not been run on this Windows machine. Static checks can catch formatting problems, but they cannot prove movement or MLX behavior.

---

## 16. Batch 7: the complete window lifecycle

The engine now owns everything from initialization through normal shutdown:

```text
Initialize player and MLX resources
             |
             v
Register event callbacks
             |
             v
Render the first frame
             |
             v
Run mlx_loop until ESC or red cross
             |
             v
Return to main and call free_all
```

This gives us one normal-exit route instead of separate cleanup logic inside different callbacks.

### 16.1 `engine_start()` now includes the loop

After texture initialization, startup does:

```c
register_events(game);
render_frame(game);
mlx_loop(game->mlx);
```

The initial `render_frame()` creates and displays a complete image before entering the loop. It also means the expose callback has an existing frame to redisplay.

`mlx_loop()` returns after `mlx_loop_end()` is requested. Since `engine_start()` returns `void`, it simply returns to its caller; the development `main()` then runs `free_all()` and returns `0`.

The development main no longer registers hooks or calls `mlx_loop()` itself. Its runtime sequence is just:

```c
engine_start(&game);
free_all(&game);
return (0);
```

### 16.2 Register all events in one place

`register_events()` connects the window and callbacks:

```c
mlx_hook(game->win, EVENT_KEY_PRESS, MASK_KEY_PRESS, key_press, game);
mlx_hook(game->win, EVENT_KEY_RELEASE, MASK_KEY_RELEASE,
	key_release, game);
mlx_hook(game->win, EVENT_FOCUS_OUT, MASK_FOCUS_CHANGE, focus_out, game);
mlx_hook(game->win, EVENT_FOCUS_IN, MASK_FOCUS_CHANGE,
	expose_window, game);
mlx_hook(game->win, EVENT_EXPOSE, MASK_EXPOSE, expose_window, game);
mlx_hook(game->win, EVENT_DESTROY, MASK_NO_EVENT, close_window, game);
mlx_loop_hook(game->mlx, render_frame, game);
```

The event numbers and masks match this repository's Linux MiniLibX/X11 implementation. MiniLibX applies the accumulated window masks when its loop begins.

Keeping registration together makes it easy to answer “what events does this program handle?” without searching through the renderer or development main.

### 16.3 ESC and red cross share `close_window()`

Both normal close requests need exactly the same action:

```c
int	close_window(t_game *game)
{
	if (game && game->mlx)
		mlx_loop_end(game->mlx);
	return (0);
}
```

ESC reaches it through:

```c
if (keycode == KEY_ESC)
	return (close_window(game));
```

The window's red cross is registered directly to the same function through `EVENT_DESTROY`.

In this MiniLibX version, the window-manager close message is routed to the `DestroyNotify` hook. The callback asks the loop to end; it does not destroy the window itself.

The resulting path is:

```text
ESC or red cross
       |
       v
close_window()
       |
       v
mlx_loop_end()
       |
       v
mlx_loop() returns
       |
       v
main -> free_all -> return 0
```

> **Evaluation question: why does `close_window()` not call `mlx_destroy_window()` directly?**
>
> Its job is to end the event loop, not become a second cleanup implementation. The caller performs the complete ordered cleanup after the loop returns, keeping ESC, red cross, and error handling consistent.

### 16.4 Focus loss clears every held key

Imagine holding W, switching windows, and releasing W while cub3D is not focused. Our window may never receive that release event. Without a reset, the player could keep moving when focus returns.

`focus_out()` therefore sets all six key fields to zero:

```c
game->keys.w = 0;
game->keys.a = 0;
game->keys.s = 0;
game->keys.d = 0;
game->keys.left = 0;
game->keys.right = 0;
```

The next render after focus loss sees no held movement or rotation keys. To move after returning, the user presses a key again.

No key release is fabricated and no map/player position is changed by this callback.

### 16.5 Expose redraws without updating gameplay

The expose/focus-return callback is deliberately small:

```c
if (!game || !game->mlx || !game->win || !game->frame.ptr)
	return (0);
mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
return (0);
```

It displays the existing frame but does **not** call `update_player()` or recalculate the camera. Redrawing a window should not move the player.

The normal loop hook continues producing new frames during gameplay. Expose handling gives the window an immediate way to restore its current image after exposure or focus return.

> **Evaluation question: why not use `render_frame()` as the expose callback?**
>
> `render_frame()` updates the player before drawing. An expose event is a window-management event, not a gameplay tick, so `expose_window()` only presents the existing image.

### 16.6 Event callback tests use a tiny MLX stub

`tests/engine/test_events.c` checks callback logic without opening an X11 window. It provides a test-only `mlx_loop_end()` stub that sets an integer flag through the fake `game.mlx` pointer.

The tests cover:

- W and left-arrow press changing state to pressed;
- release clearing those states;
- release of one key not clearing a different held key;
- focus loss clearing held movement/rotation keys;
- `close_window()` requesting loop exit;
- ESC reaching the same loop-exit behavior.

This tests our callback logic, not X11 event delivery. Actual red cross, minimize, focus switching, and key behavior still require graphical testing.

On Linux:

```sh
make -C tests/engine test
```

Expected output:

```text
All pixel tests passed
All player and rotation tests passed
All raycasting tests passed
All texture tests passed
All movement tests passed
All event callback tests passed
```

### 16.7 Required interactive checks

Build and run:

```sh
make -C tests/engine re
./tests/engine/dev_scene
```

Check each behavior separately:

1. **ESC:** window closes, process exits successfully, resources are freed.
2. **Red cross:** same successful exit and cleanup.
3. **Focus loss:** hold a movement key, switch windows, release it elsewhere, return; movement must not remain stuck.
4. **Minimize/restore and focus changes:** the textured scene remains visible and the program stays responsive.
5. **Extended input:** movement and arrows still work after those window events.

Run once under Valgrind for ESC and once for red-cross exit:

```sh
valgrind --leak-check=full --show-leak-kinds=all ./tests/engine/dev_scene
```

Valgrind cannot choose the close method for you; perform the desired action while the window is open and inspect the report after shutdown.

These interactive checks are not available on the current Windows machine. The new source and test code is in place, but no graphical success is claimed until it is observed on Linux.

---

## 17. Engine-only status and later integration

The engine implementation currently stops at Batch 7. Parser integration and the final root-program build have intentionally been left for later.

Current boundaries:

- `src/main.c` and the existing `src/parsing/` files are Hamdan's work and have been restored to their pre-integration state.
- The root `Makefile` has also been restored and is not the engine development build.
- `tests/engine/` contains only engine development code, engine tests, and engine texture fixtures.
- `tests/engine/dev_scene.c` supplies the temporary hardcoded scene used by the engine.
- Parser test programs, parser fixtures, and integration delivery checks have been removed from the test harness.

Use these documents for the current work:

- `README.md`: required project headings plus the engine-only live testing guide.
- `LINUX_TEST_PROMPT.md`: an exhaustive prompt for Linux engine, visual, edge-case, and leak verification.
- This guide: engine concepts and implementation batches.

The next stage, when explicitly requested, will be integration with Hamdan's completed parser. Until then, do not claim that the root `cub3D` program builds or that `.cub` files run end to end.
