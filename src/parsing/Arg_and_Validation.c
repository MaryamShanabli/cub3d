/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Arg_and_Validation.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 15:19:40 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/12 15:18:33 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "././cub3d.h"

char	check_cub(char *myfile)
{
	size_t	file_len;

	if (!myfile)
		return (0);
	file_len = ft_strlen(myfile);
	if (file_len <= 4)
		return (0);
	if (ft_strncmp(myfile + file_len - 4, ".cub", 4) != 0)
		return (0);
	if (myfile[file_len - 5] == '/')
		return (0);
	return (1);
}

void	init_scene(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		scene->tex_path[i] = NULL;
		i++;
	}
	scene->floor_color = -1;
	scene->ceil_color = -1;
	scene->map.grid = NULL;
	scene->map.width = 0;
	scene->map.height = 0;
	scene->spawn_x = -1;
	scene->spawn_y = -1;
	scene->spawn_dir = 0;
	scene->fd = -1;
	scene->curr_line = NULL;
	scene->gnl_remainder = NULL;
}

void	finalize_grid(t_game *game)
{
	int		y;
	char	*padded;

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

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t' || line[i] == '\n'
		|| line[i] == '\r')
		i++;
	return (line[i] == '\0');
}

int	is_ws(char c)
{
	return (c == ' ' || c == '\t' || c == '\r');
}
