/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include <math.h>

static void	movement_vector(t_game *game, double move[2])
{
	t_player	*p;
	t_keys		*k;
	int			forward;
	int			strafe;

	p = &game->player;
	k = &game->keys;
	forward = k->w - k->s;
	strafe = k->d - k->a;
	move[0] = forward * p->dir_x - strafe * p->dir_y;
	move[1] = forward * p->dir_y + strafe * p->dir_x;
}

static double	clamp_position(double value, int limit)
{
	if (value < 0.0)
		return (0.0);
	if (value > (double)(limit - 1))
		return ((double)(limit - 1));
	return (value);
}

void	move_player(t_game *game)
{
	double	move[2];
	double	length;
	int		width;
	int		height;

	if (!game)
		return ;
	if (!game->scene.map.grid)
		return ;
	width = game->scene.map.width;
	height = game->scene.map.height;
	if (width <= 0 || height <= 0)
		return ;
	movement_vector(game, move);
	length = sqrt(move[0] * move[0] + move[1] * move[1]);
	if (length == 0.0)
		return ;
	game->player.pos_x += move[0] / length * MOVE_SPEED;
	game->player.pos_y += move[1] / length * MOVE_SPEED;
	game->player.pos_x = clamp_position(game->player.pos_x, width);
	game->player.pos_y = clamp_position(game->player.pos_y, height);
}
