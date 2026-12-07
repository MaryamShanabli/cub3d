/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:14:21 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"
#include <math.h>

static int	view_math_is_valid(t_player *player)
{
	double	dir_length_squared;

	dir_length_squared = player->dir_x * player->dir_x
		+ player->dir_y * player->dir_y;
	if (dir_length_squared != 1.0)
		return (0);
	if (player->dir_x * player->plane_x
		+ player->dir_y * player->plane_y != 0.0)
		return (0);
	return (1);
}

static int	test_spawn(char spawn, int index)
{
	const double	directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
	const double	planes[4][2] = {{CAMERA_PLANE, 0},
		{-CAMERA_PLANE, 0}, {0, -CAMERA_PLANE}, {0, CAMERA_PLANE}};
	t_game			game;

	ft_bzero(&game, sizeof(game));
	game.scene.spawn_x = 4;
	game.scene.spawn_y = 2;
	game.scene.spawn_dir = spawn;
	if (!init_player(&game))
		return (0);
	if (game.player.pos_x != 4.5 || game.player.pos_y != 2.5)
		return (0);
	if (game.player.dir_x != directions[index][0]
		|| game.player.dir_y != directions[index][1])
		return (0);
	if (game.player.plane_x != planes[index][0]
		|| game.player.plane_y != planes[index][1])
		return (0);
	if (!view_math_is_valid(&game.player))
		return (0);
	return (1);
}

static int	test_invalid_spawn(void)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	game.scene.spawn_dir = 'X';
	if (init_player(&game))
		return (0);
	if (game.player.pos_x != 0.0 || game.player.pos_y != 0.0)
		return (0);
	if (init_player(NULL))
		return (0);
	return (1);
}

static int	test_rotation(void)
{
	t_game	game;
	double	length_squared;

	ft_bzero(&game, sizeof(game));
	game.scene.spawn_dir = 'N';
	init_player(&game);
	game.keys.right = 1;
	rotate_player(&game);
	if (!(game.player.dir_x > 0.0 && game.player.dir_y < 0.0))
		return (0);
	length_squared = game.player.dir_x * game.player.dir_x
		+ game.player.dir_y * game.player.dir_y;
	if (fabs(length_squared - 1.0) > 0.000001)
		return (0);
	if (fabs(game.player.dir_x * game.player.plane_x
			+ game.player.dir_y * game.player.plane_y) > 0.000001)
		return (0);
	game.keys.right = 0;
	game.keys.left = 1;
	rotate_player(&game);
	if (fabs(game.player.dir_x) > 0.000001
		|| fabs(game.player.dir_y + 1.0) > 0.000001)
		return (0);
	return (1);
}

int	main(void)
{
	const char	*spawns = "NSWE";
	int			i;

	i = 0;
	while (i < 4)
	{
		if (!test_spawn(spawns[i], i))
		{
			ft_putendl_fd("Player direction test failed", 2);
			return (1);
		}
		i++;
	}
	if (!test_invalid_spawn())
	{
		ft_putendl_fd("Invalid player spawn test failed", 2);
		return (1);
	}
	if (!test_rotation())
	{
		ft_putendl_fd("Player rotation test failed", 2);
		return (1);
	}
	ft_putendl_fd("All player and rotation tests passed", 1);
	return (0);
}
