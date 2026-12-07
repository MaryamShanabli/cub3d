/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_events.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

int	mlx_loop_end(void *mlx)
{
	int	*ended;

	ended = (int *)mlx;
	*ended = 1;
	return (1);
}

static int	test_keys(void)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	key_press(KEY_W, &game);
	key_press(KEY_LEFT, &game);
	if (!game.keys.w || !game.keys.left)
		return (0);
	key_release(KEY_W, &game);
	key_release(KEY_LEFT, &game);
	if (game.keys.w || game.keys.left)
		return (0);
	key_press(KEY_A, &game);
	key_release(KEY_W, &game);
	if (!game.keys.a || game.keys.w)
		return (0);
	return (1);
}

static int	test_focus_and_close(void)
{
	t_game	game;
	int		ended;

	ft_bzero(&game, sizeof(game));
	ended = 0;
	game.mlx = &ended;
	game.keys.w = 1;
	game.keys.right = 1;
	focus_out(&game);
	if (game.keys.w || game.keys.right)
		return (0);
	close_window(&game);
	if (ended != 1)
		return (0);
	ended = 0;
	key_press(KEY_ESC, &game);
	if (ended != 1)
		return (0);
	return (1);
}

int	main(void)
{
	if (!test_keys())
	{
		ft_putendl_fd("Key state test failed", 2);
		return (1);
	}
	if (!test_focus_and_close())
	{
		ft_putendl_fd("Focus or close callback test failed", 2);
		return (1);
	}
	ft_putendl_fd("All event callback tests passed", 1);
	return (0);
}
