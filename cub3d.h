#ifndef CUB3D_H
# define CUB3D_H

# include "libft.h"
# include "get_next_line.h"
# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>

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
	int		spawn_x;		/* Hamdan fills, Maryam builds player from it */
	int		spawn_y;
	char	spawn_dir;		/* N, S, E or W */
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

char check_cub(char *myfile);
void init_scene(t_scene *scene);
void free_scene(t_scene * scene);
void free_engine(t_game *game);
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
#endif
