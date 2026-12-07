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

static int	walkable(t_map *map, double x, double y)
{
	int		map_x;
	int		map_y;
	char	cell;

	if (!map || !map->grid || !(x >= 0.0) || !(y >= 0.0))
		return (0);
	if (x >= map->width || y >= map->height)
		return (0);
	map_x = (int)x;
	map_y = (int)y;
	if (!map->grid[map_y])
		return (0);
	cell = map->grid[map_y][map_x];
	return (cell == '0' || cell == 'N' || cell == 'S'
		|| cell == 'E' || cell == 'W');
}

static int	can_stand(t_map *map, double x, double y)
{
	return (walkable(map, x - PLAYER_RADIUS, y - PLAYER_RADIUS)
		&& walkable(map, x + PLAYER_RADIUS, y - PLAYER_RADIUS)
		&& walkable(map, x - PLAYER_RADIUS, y + PLAYER_RADIUS)
		&& walkable(map, x + PLAYER_RADIUS, y + PLAYER_RADIUS));
}

static void	move_with_collisions(t_game *game, double move_x, double move_y)
{
	t_player	*player;
	double		new_x;
	double		new_y;

	player = &game->player;
	new_x = player->pos_x + move_x;
	new_y = player->pos_y + move_y;
	if (can_stand(&game->scene.map, new_x, player->pos_y))
		player->pos_x = new_x;
	if (can_stand(&game->scene.map, player->pos_x, new_y))
		player->pos_y = new_y;
}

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

void	move_player(t_game *game)
{
	double	move[2];
	double	length;

	if (!game)
		return ;
	movement_vector(game, move);
	length = sqrt(move[0] * move[0] + move[1] * move[1]);
	if (length == 0.0)
		return ;
	move_with_collisions(game, move[0] / length * MOVE_SPEED,
		move[1] / length * MOVE_SPEED);
}
