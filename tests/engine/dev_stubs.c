/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dev_stubs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 01:35:42 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

void	free_all(t_game *game)
{
	if (!game)
		return ;
	dev_free_scene(&game->scene);
	free_engine(game);
}

void	exit_error(t_game *game, char *msg)
{
	free_all(game);
	ft_putstr_fd("Error\n", 2);
	if (msg)
		ft_putendl_fd(msg, 2);
	else
		ft_putendl_fd("Unknown engine error", 2);
	exit(1);
}
