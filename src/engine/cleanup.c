/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 01:35:42 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 01:35:42 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include <stdlib.h>

static void	destroy_image(void *mlx, t_img *img)
{
	if (mlx && img->ptr)
		mlx_destroy_image(mlx, img->ptr);
	img->ptr = NULL;
	img->addr = NULL;
}

void	free_engine(t_game *game)
{
	int	i;

	if (!game)
		return ;
	destroy_image(game->mlx, &game->frame);
	i = 0;
	while (i < 4)
	{
		destroy_image(game->mlx, &game->tex[i]);
		i++;
	}
	if (game->mlx && game->win)
		mlx_destroy_window(game->mlx, game->win);
	game->win = NULL;
	if (game->mlx)
		mlx_destroy_display(game->mlx);
	free(game->mlx);
	game->mlx = NULL;
}
