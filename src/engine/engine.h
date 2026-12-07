/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_H
# define ENGINE_H

# include "cub3d.h"
# include "mlx.h"

# define WIN_WIDTH 800
# define WIN_HEIGHT 600
# define WIN_TITLE "cub3D"
# define CAMERA_PLANE 0.66
# define MOVE_SPEED 0.05
# define ROT_SPEED 0.05
# define PLAYER_RADIUS 0.2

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
# define MASK_FOCUS_CHANGE (1L << 21)
# define MASK_EXPOSE (1L << 15)
# define MASK_NO_EVENT 0L

typedef struct s_ray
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
