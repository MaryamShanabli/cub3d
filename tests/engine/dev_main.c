/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dev_main.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 23:51:10 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(game));
	if (!dev_init_scene(&game))
		exit_error(&game, "Could not create the development scene");
	if (argc > 2)
		exit_error(&game, "Usage: dev_scene [bad_texture_index]");
	if (argc == 2 && !dev_bad_texture(&game, argv[1]))
		exit_error(&game, "Invalid development texture index");
	engine_start(&game);
	free_all(&game);
	return (0);
}
