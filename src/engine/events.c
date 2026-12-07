/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static void	set_key(t_keys *keys, int keycode, int state)
{
	if (keycode == KEY_W)
		keys->w = state;
	else if (keycode == KEY_A)
		keys->a = state;
	else if (keycode == KEY_S)
		keys->s = state;
	else if (keycode == KEY_D)
		keys->d = state;
	else if (keycode == KEY_LEFT)
		keys->left = state;
	else if (keycode == KEY_RIGHT)
		keys->right = state;
}

int	close_window(t_game *game)
{
	if (game && game->mlx)
		mlx_loop_end(game->mlx);
	return (0);
}

int	key_press(int keycode, t_game *game)
{
	if (!game)
		return (0);
	if (keycode == KEY_ESC)
		return (close_window(game));
	set_key(&game->keys, keycode, 1);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (!game)
		return (0);
	set_key(&game->keys, keycode, 0);
	return (0);
}

int	focus_out(t_game *game)
{
	if (!game)
		return (0);
	game->keys.w = 0;
	game->keys.a = 0;
	game->keys.s = 0;
	game->keys.d = 0;
	game->keys.left = 0;
	game->keys.right = 0;
	return (0);
}
