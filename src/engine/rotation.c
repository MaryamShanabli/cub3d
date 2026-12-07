/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 22:17:29 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include <math.h>

static void	rotate_vector(double *x, double *y, double cos_a, double sin_a)
{
	double	old_x;

	old_x = *x;
	*x = *x * cos_a - *y * sin_a;
	*y = old_x * sin_a + *y * cos_a;
}

void	rotate_player(t_game *game)
{
	double	angle;
	double	cos_a;
	double	sin_a;

	if (!game)
		return ;
	angle = 0.0;
	if (game->keys.left)
		angle -= ROT_SPEED;
	if (game->keys.right)
		angle += ROT_SPEED;
	if (angle == 0.0)
		return ;
	cos_a = cos(angle);
	sin_a = sin(angle);
	rotate_vector(&game->player.dir_x, &game->player.dir_y, cos_a, sin_a);
	rotate_vector(&game->player.plane_x, &game->player.plane_y, cos_a, sin_a);
}

void	update_player(t_game *game)
{
	if (!game)
		return ;
	move_player(game);
	rotate_player(game);
}
