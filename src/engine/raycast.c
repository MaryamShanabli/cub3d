/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include <math.h>

static void	setup_ray(t_game *game, int x, t_ray *ray)
{
	t_player	*player;

	player = &game->player;
	ray->camera_x = 2.0 * x / game->frame.width - 1.0;
	ray->dir_x = player->dir_x + player->plane_x * ray->camera_x;
	ray->dir_y = player->dir_y + player->plane_y * ray->camera_x;
	ray->map_x = (int)player->pos_x;
	ray->map_y = (int)player->pos_y;
	if (ray->dir_x == 0.0)
		ray->delta_x = 1e30;
	else
		ray->delta_x = fabs(1.0 / ray->dir_x);
	if (ray->dir_y == 0.0)
		ray->delta_y = 1e30;
	else
		ray->delta_y = fabs(1.0 / ray->dir_y);
}

static void	set_steps(t_game *game, t_ray *ray)
{
	t_player	*p;

	p = &game->player;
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
	if (ray->dir_y < 0.0)
	{
		ray->step_y = -1;
		ray->side_y = (p->pos_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_y = (ray->map_y + 1.0 - p->pos_y) * ray->delta_y;
	}
}

static void	advance_ray(t_ray *ray)
{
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
}

static int	find_wall(t_game *game, t_ray *ray)
{
	char	cell;

	while (1)
	{
		advance_ray(ray);
		if (ray->map_x < 0 || ray->map_y < 0
			|| ray->map_x >= game->scene.map.width
			|| ray->map_y >= game->scene.map.height
			|| !game->scene.map.grid[ray->map_y])
			return (0);
		cell = game->scene.map.grid[ray->map_y][ray->map_x];
		if (cell == '1')
			return (1);
		if (cell != '0' && cell != 'N' && cell != 'S'
			&& cell != 'E' && cell != 'W')
			return (0);
	}
}

int	cast_ray(t_game *game, int x, t_ray *ray)
{
	if (!game || !ray || !game->scene.map.grid)
		return (0);
	if (x < 0 || x >= game->frame.width || game->frame.width <= 0
		|| game->scene.map.width <= 0 || game->scene.map.height <= 0)
		return (0);
	setup_ray(game, x, ray);
	if (ray->dir_x == 0.0 && ray->dir_y == 0.0)
		return (0);
	set_steps(game, ray);
	if (!find_wall(game, ray))
		return (0);
	if (ray->side == 0)
		ray->perp_dist = ray->side_x - ray->delta_x;
	else
		ray->perp_dist = ray->side_y - ray->delta_y;
	if (!(ray->perp_dist > 0.0))
		return (0);
	return (1);
}
