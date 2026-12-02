/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dev_scene.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 00:20:55 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

static int	dev_init_textures(t_game *game)
{
	char	*paths[4];
	int		i;

	paths[NORTH] = "tests/engine/fixtures/textures/north.xpm";
	paths[SOUTH] = "tests/engine/fixtures/textures/south.xpm";
	paths[WEST] = "tests/engine/fixtures/textures/west.xpm";
	paths[EAST] = "tests/engine/fixtures/textures/east.xpm";
	i = 0;
	while (i < 4)
	{
		game->scene.tex_path[i] = ft_strdup(paths[i]);
		if (!game->scene.tex_path[i])
			return (0);
		i++;
	}
	return (1);
}

static int	dev_init_map(t_game *game)
{
	char	*rows[5];
	int		i;

	rows[0] = "111111111";
	rows[1] = "100000001";
	rows[2] = "1000N0001";
	rows[3] = "100000001";
	rows[4] = "111111111";
	game->scene.map.grid = ft_calloc(6, sizeof(char *));
	if (!game->scene.map.grid)
		return (0);
	i = 0;
	while (i < 5)
	{
		game->scene.map.grid[i] = ft_strdup(rows[i]);
		if (!game->scene.map.grid[i])
			return (0);
		i++;
	}
	game->scene.map.width = 9;
	game->scene.map.height = 5;
	return (1);
}

int	dev_init_scene(t_game *game)
{
	game->scene.floor_color = 0x00646464;
	game->scene.ceil_color = 0x0087CEEB;
	game->scene.spawn_x = 4;
	game->scene.spawn_y = 2;
	game->scene.spawn_dir = 'N';
	if (!dev_init_textures(game))
		return (0);
	if (!dev_init_map(game))
		return (0);
	return (1);
}

static void	dev_free_map(t_map *map)
{
	int	i;

	i = 0;
	if (!map->grid)
		return ;
	while (map->grid[i])
	{
		free(map->grid[i]);
		i++;
	}
	free(map->grid);
	map->grid = NULL;
	map->width = 0;
	map->height = 0;
}

void	dev_free_scene(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		free(scene->tex_path[i]);
		scene->tex_path[i] = NULL;
		i++;
	}
	dev_free_map(&scene->map);
}
