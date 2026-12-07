/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dev_failures.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

int	dev_bad_texture(t_game *game, char *arg)
{
	int		index;
	char	*bad_path;

	if (!arg || arg[0] < '0' || arg[0] > '3' || arg[1] != '\0')
		return (0);
	index = arg[0] - '0';
	bad_path = ft_strdup("tests/engine/fixtures/textures/missing.xpm");
	if (!bad_path)
		return (0);
	free(game->scene.tex_path[index]);
	game->scene.tex_path[index] = bad_path;
	return (1);
}
