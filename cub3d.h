#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include "get_next_line.h"
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include "mlx.h"

# define WIN_WIDTH 800
# define WIN_HEIGHT 600
# define WIN_TITLE "cub3D"
# define CAMERA_PLANE 0.66
# define MOVE_SPEED 0.05
# define ROT_SPEED 0.05

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_ESC 65307

# define EVENT_KEY_PRESS 2
# define EVENT_KEY_RELEASE 3
# define EVENT_FOCUS_IN 9
# define EVENT_FOCUS_OUT 10
# define EVENT_EXPOSE 12
# define EVENT_DESTROY 17
# define MASK_KEY_PRESS 1L
# define MASK_KEY_RELEASE 2L
# define MASK_FOCUS_CHANGE 0x200000L
# define MASK_EXPOSE 0x8000L
# define MASK_NO_EVENT 0L

typedef enum e_side		/* BOTH: index for tex_path[] and tex[] */
{
	NORTH,
	SOUTH,
	WEST,
	EAST
}	t_side;

typedef struct s_map	/* Hamdan writes it, Maryam reads it */
{
	char	**grid;		/* padded to a rectangle, spaces kept */
	int		width;
	int		height;
}	t_map;

typedef struct s_scene	/* HANDOFF: Hamdan fills it, Maryam only reads it */
{
	int		fd;
	char	*curr_line;
	char	*tex_path[4];	/* Hamdan fills, Maryam loads images from it */
	int		floor_color;	/* Hamdan fills, Maryam draws with it */
	int		ceil_color;
	t_map	map;
	int		spawn_x;	/* Hamdan fills, Maryam builds player from it */
	int		spawn_y;
	char	spawn_dir;	/* N, S, E or W */
}	t_scene;

typedef struct s_img	/* Maryam only: one MLX image */
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player	/* Maryam only */
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;	/* camera plane, sets the field of view */
	double	plane_y;
}	t_player;

typedef struct s_keys	/* Maryam only: 1 means pressed, 0 means released */
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_game	/* BOTH: one instance, zeroed at start of main */
{
	t_scene	scene;	/* Hamdan's part */
	void	*mlx;	/* below: Maryam's part */
	void	*win;
	t_img	frame;
	t_img	tex[4];
	t_player	player;
	t_keys	keys;
}	t_game;

typedef struct s_ray	/* Maryam only: one cast ray */
{
	double	camera_x;
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
	double	wall_x;
	int		tex_x;
}	t_ray;

/* parser API: Hamdan fills the scene, Maryam only reads it */
char check_cub(char *myfile);
void init_scene(t_scene *scene);
void free_scene(t_scene * scene);
void free_all(t_game *game) ;
void exit_error(t_game *game, char *msg);
void	free_split(char **arr);
int	parse_rgb_component(char *str);
int	count_commas(char *line);
void	parse_color(t_game *game, int *target, char *line);
void	pars_map(t_game *game, char **tex_path, char *line);
int	all_elements_set(t_scene *scene);
int	parse_element_line(char *line, t_game *game);
int	is_empty_line(char *line);
char	*pad_row(t_game *game, char *line, int width);
void	add_map_line(t_game *game, char *line);
void	finalize_grid(t_game *game);
void	parse_cub_file(char *file_path, t_game *game);
int	is_player_char(char c);
 int	is_valid_map_char(char c);
 void	check_surroundings(t_game *game, int x, int y);
void	validate_map(t_game *game);

/* engine API: Maryam only */
void	engine_start(t_game *game);
int		init_player(t_game *game);
void	init_textures(t_game *game);
int		cast_ray(t_game *game, int x, t_ray *ray);
int		ray_wall_side(const t_ray *ray);
void	project_wall(t_ray *ray, int screen_height);
void	draw_wall(t_game *game, int x, t_ray *ray);
void	img_put_pixel(t_img *img, int x, int y, int color);
int		texture_pixel(const t_img *img, int x, int y);
void	move_player(t_game *game);
void	rotate_player(t_game *game);
void	update_player(t_game *game);
int		key_press(int keycode, t_game *game);
int		key_release(int keycode, t_game *game);
int		close_window(t_game *game);
int		focus_out(t_game *game);
int		expose_window(t_game *game);
void	register_events(t_game *game);
int		render_frame(t_game *game);
void	free_engine(t_game *game);

#endif
