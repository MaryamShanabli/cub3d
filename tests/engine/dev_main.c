/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dev_main.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 01:35:42 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

int	main(void)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	if (!dev_init_scene(&game))
		exit_error(&game, "Could not create the development scene");
	engine_start(&game);
	ft_putendl_fd("Engine initialization succeeded", 1);
	free_all(&game);
	return (0);
}
