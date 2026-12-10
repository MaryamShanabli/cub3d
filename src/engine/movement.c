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

#include "cub3d.h"
#include <math.h>

#define PLAYER_RADIUS 0.1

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

static int	is_wall(t_game *game, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_y < 0
		|| map_x >= game->scene.map.width
		|| map_y >= game->scene.map.height)
		return (1);
	if (!game->scene.map.grid[map_y])
		return (1);
	return (game->scene.map.grid[map_y][map_x] == '1');
}

static int	blocked(t_game *game, double x, double y)
{
	return (is_wall(game, x - PLAYER_RADIUS, y - PLAYER_RADIUS)
		|| is_wall(game, x + PLAYER_RADIUS, y - PLAYER_RADIUS)
		|| is_wall(game, x - PLAYER_RADIUS, y + PLAYER_RADIUS)
		|| is_wall(game, x + PLAYER_RADIUS, y + PLAYER_RADIUS));
}

static void	apply_move(t_game *game, double move[2], double length)
{
	double	next_x;
	double	next_y;

	next_x = game->player.pos_x + move[0] / length * MOVE_SPEED;
	next_y = game->player.pos_y + move[1] / length * MOVE_SPEED;
	if (!blocked(game, next_x, game->player.pos_y))
		game->player.pos_x = next_x;
	if (!blocked(game, game->player.pos_x, next_y))
		game->player.pos_y = next_y;
}

void	move_player(t_game *game)
{
	double	move[2];
	double	length;

	if (!game)
		return ;
	if (!game->scene.map.grid)
		return ;
	if (game->scene.map.width <= 0 || game->scene.map.height <= 0)
		return ;
	movement_vector(game, move);
	length = sqrt(move[0] * move[0] + move[1] * move[1]);
	if (length == 0.0)
		return ;
	apply_move(game, move, length);
}
