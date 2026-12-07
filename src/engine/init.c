/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 01:35:42 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static void	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		exit_error(game, "MiniLibX initialization failed");
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, WIN_TITLE);
	if (!game->win)
		exit_error(game, "Window creation failed");
}

static void	init_frame(t_game *game)
{
	t_img	*frame;

	frame = &game->frame;
	frame->width = WIN_WIDTH;
	frame->height = WIN_HEIGHT;
	frame->ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!frame->ptr)
		exit_error(game, "Frame image creation failed");
	frame->addr = mlx_get_data_addr(frame->ptr, &frame->bpp,
			&frame->line_len, &frame->endian);
	if (!frame->addr)
		exit_error(game, "Frame image data is unavailable");
}

void	engine_start(t_game *game)
{
	if (!game)
		exit_error(NULL, "Invalid game state");
	if (game->mlx)
		exit_error(game, "Engine initialized twice");
	if (!init_player(game))
		exit_error(game, "Invalid player spawn direction");
	init_window(game);
	init_frame(game);
	init_textures(game);
	register_events(game);
	render_frame(game);
	mlx_loop(game->mlx);
}
