/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:14:21 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 14:14:21 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static int	spawn_index(char spawn)
{
	if (spawn == 'N')
		return (NORTH);
	if (spawn == 'S')
		return (SOUTH);
	if (spawn == 'W')
		return (WEST);
	if (spawn == 'E')
		return (EAST);
	return (-1);
}

static void	set_view(t_player *player, int index)
{
	const double	directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
	const double	planes[4][2] = {{CAMERA_PLANE, 0},
		{-CAMERA_PLANE, 0}, {0, -CAMERA_PLANE}, {0, CAMERA_PLANE}};

	player->dir_x = directions[index][0];
	player->dir_y = directions[index][1];
	player->plane_x = planes[index][0];
	player->plane_y = planes[index][1];
}

int	init_player(t_game *game)
{
	t_player	*player;
	int			index;

	if (!game)
		return (0);
	index = spawn_index(game->scene.spawn_dir);
	if (index < 0)
		return (0);
	player = &game->player;
	set_view(player, index);
	player->pos_x = game->scene.spawn_x + 0.5;
	player->pos_y = game->scene.spawn_y + 0.5;
	return (1);
}
