/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_render.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include <math.h>

static void	set_wall_x(t_game *game, t_ray *ray)
{
	t_player	*player;

	player = &game->player;
	if (ray->side == 0)
		ray->wall_x = player->pos_y + ray->perp_dist * ray->dir_y;
	else
		ray->wall_x = player->pos_x + ray->perp_dist * ray->dir_x;
	ray->wall_x -= floor(ray->wall_x);
}

static void	set_tex_x(t_ray *ray, t_img *tex)
{
	ray->tex_x = (int)(ray->wall_x * tex->width);
	if (ray->tex_x < 0)
		ray->tex_x = 0;
	if (ray->tex_x >= tex->width)
		ray->tex_x = tex->width - 1;
	if ((ray->side == 0 && ray->dir_x > 0.0)
		|| (ray->side == 1 && ray->dir_y < 0.0))
		ray->tex_x = tex->width - ray->tex_x - 1;
}

static void	draw_texture_column(t_game *game, int x, t_ray *ray, t_img *tex)
{
	double	step;
	double	pos;
	int		y;
	int		tex_y;

	if (ray->line_height <= 0)
		return ;
	step = (double)tex->height / ray->line_height;
	pos = (ray->draw_start - game->frame.height / 2.0
			+ ray->line_height / 2.0) * step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		tex_y = (int)pos;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		img_put_pixel(&game->frame, x, y,
			texture_pixel(tex, ray->tex_x, tex_y));
		pos += step;
		y++;
	}
}

void	draw_wall(t_game *game, int x, t_ray *ray)
{
	t_img	*tex;

	tex = &game->tex[ray_wall_side(ray)];
	set_wall_x(game, ray);
	set_tex_x(ray, tex);
	draw_texture_column(game, x, ray, tex);
}
