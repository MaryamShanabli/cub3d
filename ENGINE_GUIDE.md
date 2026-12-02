# cub3D Engine — Understanding It Step by Step

This guide follows the real project as we build it. Right now, **Batches 0 and 1 have code in place**: we have the development scene, test fixtures, MLX initialization, frame creation, and real engine cleanup. Batch 1 still needs to be compiled and run on Linux before we call it verified. Raycasting, drawing, textures, and controls come next.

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

## 11. Next: drawing something into the empty frame

Batch 1 gives us `frame.addr` and its memory-layout information, but we have not written a single pixel yet.

Batch 2 will add a small, bounds-checked pixel function and use it to draw the ceiling and floor colors. Then we can finally connect these ideas:

```text
screen coordinates (x, y)
        +
image layout (bpp, line_len)
        |
        v
one exact destination inside frame.addr
```

After that, the harness will display an actual rendered image instead of only testing initialization and cleanup.
