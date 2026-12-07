/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   projection.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

int	ray_wall_side(const t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir_x > 0.0)
			return (WEST);
		return (EAST);
	}
	if (ray->dir_y > 0.0)
		return (NORTH);
	return (SOUTH);
}

void	project_wall(t_ray *ray, int screen_height)
{
	double	distance;
	double	projected;

	if (!ray || screen_height <= 0)
		return ;
	distance = ray->perp_dist;
	if (!(distance > 0.0001))
		distance = 0.0001;
	projected = screen_height / distance;
	ray->line_height = (int)projected;
	ray->draw_start = screen_height / 2 - ray->line_height / 2;
	ray->draw_end = screen_height / 2 + ray->line_height / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= screen_height)
		ray->draw_end = screen_height - 1;
}
