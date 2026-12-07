/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:40:34 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static void	fill_rows(t_img *frame, int start, int end, int color)
{
	int	x;
	int	y;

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
}

static void	draw_background(t_game *game)
{
	int	split;

	split = game->frame.height / 2;
	fill_rows(&game->frame, 0, split, game->scene.ceil_color);
	fill_rows(&game->frame, split, game->frame.height,
		game->scene.floor_color);
}

int	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	if (!game || !game->mlx || !game->win || !game->frame.ptr)
		return (0);
	update_player(game);
	draw_background(game);
	x = 0;
	while (x < game->frame.width)
	{
		if (cast_ray(game, x, &ray))
		{
			project_wall(&ray, game->frame.height);
			draw_wall(game, x, &ray);
		}
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
