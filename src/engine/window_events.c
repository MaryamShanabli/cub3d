/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

int	expose_window(t_game *game)
{
	if (!game || !game->mlx || !game->win || !game->frame.ptr)
		return (0);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}

void	register_events(t_game *game)
{
	if (!game)
		return ;
	mlx_hook(game->win, EVENT_KEY_PRESS, MASK_KEY_PRESS, key_press, game);
	mlx_hook(game->win, EVENT_KEY_RELEASE, MASK_KEY_RELEASE,
		key_release, game);
	mlx_hook(game->win, EVENT_FOCUS_OUT, MASK_FOCUS_CHANGE, focus_out, game);
	mlx_hook(game->win, EVENT_FOCUS_IN, MASK_FOCUS_CHANGE,
		expose_window, game);
	mlx_hook(game->win, EVENT_EXPOSE, MASK_EXPOSE, expose_window, game);
	mlx_hook(game->win, EVENT_DESTROY, MASK_NO_EVENT, close_window, game);
	mlx_loop_hook(game->mlx, render_frame, game);
}
