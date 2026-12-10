/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 21:29:06 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/05 21:55:12 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "././cub3d.h"

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

 int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == ' ' || is_player_char(c));
}

void	check_surroundings(t_game *game, int x, int y)
{
	t_map	*map;

	map = &game->scene.map;
	if (y == 0 || y == map->height - 1 || x == 0 || x == map->width - 1)
		exit_error(game, "Map is not closed by walls (edge breach)");
	if (map->grid[y - 1][x] == ' ' || map->grid[y + 1][x] == ' '
		|| map->grid[y][x - 1] == ' ' || map->grid[y][x + 1] == ' ')
		exit_error(game, "Map is not closed by walls (adjacent space)");
}
static void	validate_map_cell(t_game *game, int x, int y, int *player_count)
{
	char	c;

	c = game->scene.map.grid[y][x];
	if (!is_valid_map_char(c))
		exit_error(game, "Invalid character in map");
	if (is_player_char(c))
	{
		(*player_count)++;
		game->scene.spawn_x = x;
		game->scene.spawn_y = y;
		game->scene.spawn_dir = c;
	}
	if (c == '0' || is_player_char(c))
		check_surroundings(game, x, y);
}

void	validate_map(t_game *game)
{
	int	y;
	int	x;
	int	player_count;

	player_count = 0;
	y = -1;
	while (++y < game->scene.map.height)
	{
		x = -1;
		while (++x < game->scene.map.width)
			validate_map_cell(game, x, y, &player_count);
	}
	if (player_count != 1)
		exit_error(game, "Map must have exactly one player");
}

// void	validate_map(t_game *game)
// {
// 	int		y;
// 	int		x;
// 	int		player_count;
// 	char	c;

// 	player_count = 0;
// 	y = -1;
// 	while (++y < game->scene.map.height)
// 	{
// 		x = -1;
// 		while (++x < game->scene.map.width)
// 		{
// 			c = game->scene.map.grid[y][x];
// 			if (!is_valid_map_char(c))
// 				exit_error(game, "Invalid character in map");
// 			if (is_player_char(c))
// 			{
// 				player_count++;
// 				game->scene.spawn_x = x;
// 				game->scene.spawn_y = y;
// 				game->scene.spawn_dir = c;
// 			}
// 			if (c == '0' || is_player_char(c))
// 				check_surroundings(game, x, y);
// 		}
// 	}
// 	if (player_count != 1)
// 		exit_error(game, "Map must have exactly one player");
// }
