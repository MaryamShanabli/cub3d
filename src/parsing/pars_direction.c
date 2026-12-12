/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_direction.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 20:57:49 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/12 15:18:26 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "././cub3d.h"

void	pars_map(t_game *game, char **tex_path, char *line)
{
	int	i;
	int	len;
	int	fd;

	if (*tex_path != NULL)
		exit_error(game, "Duplicate texture identifier");
	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	len = ft_strlen(&line[i]);
	while (len > 0 && (line[i + len - 1] == '\n' || line[i + len - 1] == ' '
			|| line[i + len - 1] == '\t' || line[i + len - 1] == '\r'))
		len--;
	if (len == 0)
		exit_error(game, "Empty texture path");
	line[i + len] = '\0';
	fd = open(&line[i], O_RDONLY);
	if (fd < 0)
		exit_error(game, "Cannot open texture file");
	close(fd);
	*tex_path = ft_strdup(&line[i]);
	if (!*tex_path)
		exit_error(game, "Malloc failed in pars_map");
}

int	all_elements_set(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (!scene->tex_path[i])
			return (0);
		i++;
	}
	if (scene->floor_color == -1 || scene->ceil_color == -1)
		return (0);
	return (1);
}

int	parse_texture_id(t_game *game, char *s)
{
	if (!ft_strncmp(s, "NO", 2) && (s[2] == ' ' || s[2] == '\t'))
		pars_map(game, &game->scene.tex_path[NORTH], s + 2);
	else if (!ft_strncmp(s, "SO", 2) && (s[2] == ' ' || s[2] == '\t'))
		pars_map(game, &game->scene.tex_path[SOUTH], s + 2);
	else if (!ft_strncmp(s, "WE", 2) && (s[2] == ' ' || s[2] == '\t'))
		pars_map(game, &game->scene.tex_path[WEST], s + 2);
	else if (!ft_strncmp(s, "EA", 2) && (s[2] == ' ' || s[2] == '\t'))
		pars_map(game, &game->scene.tex_path[EAST], s + 2);
	else
		return (0);
	return (1);
}

int	parse_color_id(t_game *game, char *s)
{
	if (s[0] == 'F' && (s[1] == ' ' || s[1] == '\t'))
		parse_color(game, &game->scene.floor_color, s + 1);
	else if (s[0] == 'C' && (s[1] == ' ' || s[1] == '\t'))
		parse_color(game, &game->scene.ceil_color, s + 1);
	else
		return (0);
	return (1);
}

int	parse_element_line(char *line, t_game *game)
{
	int	i;

	i = 0;
	while (is_ws(line[i]))
		i++;
	if (line[i] == '\n' || line[i] == '\0')
		return (1);
	if (parse_texture_id(game, &line[i]))
		return (1);
	if (parse_color_id(game, &line[i]))
		return (1);
	return (0);
}
