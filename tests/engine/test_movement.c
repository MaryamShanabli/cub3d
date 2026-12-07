/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_movement.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"
#include <math.h>

static void	setup_game(t_game *game, char spawn)
{
	static char	*grid[12];
	int		i;

	ft_bzero(game, sizeof(*game));
	grid[0] = "11111111111";
	grid[10] = "11111111111";
	grid[11] = NULL;
	i = 1;
	while (i < 10)
		grid[i++] = "10000000001";
	game->scene.map.grid = grid;
	game->scene.map.width = 11;
	game->scene.map.height = 11;
	game->scene.spawn_x = 5;
	game->scene.spawn_y = 5;
	game->scene.spawn_dir = spawn;
	init_player(game);
}

static int	test_moves(void)
{
	const double	dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
	const double	rights[4][2] = {{1, 0}, {-1, 0}, {0, -1}, {0, 1}};
	const char		*spawns = "NSWE";
	t_game			game;
	int				i;

	i = 0;
	while (i < 4)
	{
		setup_game(&game, spawns[i]);
		game.keys.w = 1;
		update_player(&game);
		game.keys.w = 0;
		game.keys.d = 1;
		update_player(&game);
		if (fabs(game.player.pos_x - (5.5 + (dirs[i][0] + rights[i][0])
					* MOVE_SPEED)) > 0.000001)
			return (0);
		if (fabs(game.player.pos_y - (5.5 + (dirs[i][1] + rights[i][1])
					* MOVE_SPEED)) > 0.000001)
			return (0);
		i++;
	}
	return (1);
}

static int	test_diagonal_and_opposing(void)
{
	t_game	game;
	double	dx;
	double	dy;

	setup_game(&game, 'N');
	game.keys.w = 1;
	game.keys.d = 1;
	update_player(&game);
	dx = game.player.pos_x - 5.5;
	dy = game.player.pos_y - 5.5;
	if (!(dx > 0.0 && dy < 0.0))
		return (0);
	if (fabs(sqrt(dx * dx + dy * dy) - MOVE_SPEED) > 0.000001)
		return (0);
	setup_game(&game, 'N');
	game.keys.w = 1;
	game.keys.s = 1;
	update_player(&game);
	if (game.player.pos_x != 5.5 || game.player.pos_y != 5.5)
		return (0);
	return (1);
}

static int	test_collisions(void)
{
	t_game	game;
	int		i;

	setup_game(&game, 'N');
	game.player.pos_x = 1.5;
	game.player.pos_y = 1.5;
	game.keys.w = 1;
	i = 0;
	while (i++ < 100)
		update_player(&game);
	if (game.player.pos_y < 1.0 + PLAYER_RADIUS - 0.000001
		|| game.player.pos_y > 1.5)
		return (0);
	setup_game(&game, 'N');
	game.player.pos_x = 1.5;
	game.player.pos_y = 1.5;
	game.keys.w = 1;
	game.keys.d = 1;
	i = 0;
	while (i++ < 100)
		update_player(&game);
	if (game.player.pos_x <= 1.5
		|| game.player.pos_y < 1.0 + PLAYER_RADIUS - 0.000001)
		return (0);
	return (1);
}

int	main(void)
{
	if (!test_moves() || !test_diagonal_and_opposing())
	{
		ft_putendl_fd("Movement vector test failed", 2);
		return (1);
	}
	if (!test_collisions())
	{
		ft_putendl_fd("Movement collision test failed", 2);
		return (1);
	}
	ft_putendl_fd("All movement tests passed", 1);
	return (0);
}
