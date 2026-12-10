/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 21:28:31 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/09 23:18:05 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "././cub3d.h"


int	is_empty_line(char *line)
{
	int i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t' || line[i] == '\n'
		|| line[i] == '\r')
		i++;
	return (line[i] == '\0');
}

char	*pad_row(t_game *game, char *line, int width)
{
	char *row;
	int i;

	row = malloc(sizeof(char) * (width + 1));
	if (!row)
		exit_error(game, "Malloc failed in pad_row");
	i = 0;
	while (line[i] && line[i] != '\n' && line[i] != '\r' && i < width)
	{
		row[i] = line[i];
		i++;
	}
	while (i < width)
		row[i++] = ' ';
	row[i] = '\0';
	return (row);
}

static void	helper_add_map_line(t_game *game, char **new_grid, int i)
{
	if (!new_grid[i])
	{
		free(new_grid);
		exit_error(game, "Malloc failed in add_map_line");
	}
}
void	add_map_line(t_game *game, char *line)
{
	char **new_grid;
	int len;
	int i;

	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
		len--;
	if (len > game->scene.map.width)
		game->scene.map.width = len;
	new_grid = malloc(sizeof(char *) * (game->scene.map.height + 2));
	if (!new_grid)
		exit_error(game, "Malloc failed in add_map_line");
	i = 0;
	while (i < game->scene.map.height)
	{
		new_grid[i] = game->scene.map.grid[i];
		i++;
	}
	new_grid[i] = ft_strdup(line);
	helper_add_map_line(game, new_grid, i);
	new_grid[i + 1] = NULL;
	free(game->scene.map.grid);
	game->scene.map.grid = new_grid;
	game->scene.map.height++;
}

void	finalize_grid(t_game *game)
{
	int y;
	char *padded;

	if (game->scene.map.height == 0)
		exit_error(game, "Missing map in .cub file");
	y = 0;
	while (y < game->scene.map.height)
	{
		padded = pad_row(game, game->scene.map.grid[y], game->scene.map.width);
		free(game->scene.map.grid[y]);
		game->scene.map.grid[y] = padded;
		y++;
	}
}
static void	process_cub_line(t_game *game, int *map_started)
{
	if (!(*map_started) && !parse_element_line(game->scene.curr_line, game))
	{
		if (!all_elements_set(&game->scene))
			exit_error(game, "Missing elements or unknown identifier");
		*map_started = 1;
	}
	if (*map_started)
	{
		if (is_empty_line(game->scene.curr_line))
			exit_error(game, "Empty line inside or after map");
		add_map_line(game, game->scene.curr_line);
	}
}

void	parse_cub_file(char *file_path, t_game *game)
{
	int	map_started;

	game->scene.fd = open(file_path, O_RDONLY);
	if (game->scene.fd < 0)
		exit_error(game, "Cannot open .cub file");
	map_started = 0;
	game->scene.curr_line = get_next_line(game->scene.fd);
	while (game->scene.curr_line != NULL)
	{
		process_cub_line(game, &map_started);
		free(game->scene.curr_line);
		game->scene.curr_line = get_next_line(game->scene.fd);
	}
	close(game->scene.fd);
	game->scene.fd = -1;
	finalize_grid(game);
	validate_map(game);
}
// void	parse_cub_file(char *file_path, t_game *game)
// {
// 	int map_started;

// 	game->scene.fd = open(file_path, O_RDONLY);
// 	if (game->scene.fd < 0)
// 		exit_error(game, "Cannot open .cub file");
// 	map_started = 0;
// 	game->scene.curr_line = get_next_line(game->scene.fd);
// 	while (game->scene.curr_line != NULL)
// 	{
// 		if (!map_started && !parse_element_line(game->scene.curr_line, game))
// 		{
// 			if (!all_elements_set(&game->scene))
// 				exit_error(game, "Missing elements or unknown identifier");
// 			map_started = 1;
// 		}
// 		if (map_started)
// 		{
// 			if (is_empty_line(game->scene.curr_line))
// 				exit_error(game, "Empty line inside or after map");
// 			add_map_line(game, game->scene.curr_line);
// 		}
// 		free(game->scene.curr_line);
// 		game->scene.curr_line = get_next_line(game->scene.fd);
// 	}
// 	close(game->scene.fd);
// 	game->scene.fd = -1;
// 	finalize_grid(game);
// 	validate_map(game);
// }
