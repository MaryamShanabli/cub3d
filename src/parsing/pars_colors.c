/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_colors.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 21:21:13 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/12 15:09:32 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "././cub3d.h"

int	parse_rgb_component(char *str)
{
	int	i;
	int	val;

	i = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (!ft_isdigit(str[i]))
		return (-1);
	val = 0;
	while (ft_isdigit(str[i]))
	{
		val = val * 10 + (str[i] - '0');
		if (val > 255)
			return (-1);
		i++;
	}
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' || str[i] == '\r')
		i++;
	if (str[i] != '\0')
		return (-1);
	return (val);
}

int	count_commas(char *line)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (line[i])
	{
		if (line[i] == ',')
			count++;
		i++;
	}
	return (count);
}

int	parse_single_rgb(t_game *game, char **parts, char *part)
{
	int	val;

	if (!part)
	{
		free_split(parts);
		exit_error(game, "Invalid RGB value (must be 0-255)");
	}
	val = parse_rgb_component(part);
	if (val == -1)
	{
		free_split(parts);
		exit_error(game, "Invalid RGB value (must be 0-255)");
	}
	return (val);
}

void	parse_color(t_game *game, int *target, char *line)
{
	char	**parts;
	int		rgb[3];
	int		i;

	if (*target != -1)
		exit_error(game, "Duplicate color identifier");
	if (count_commas(line) != 2)
		exit_error(game, "Invalid color format (must be R,G,B)");
	parts = ft_split(line, ',');
	if (!parts)
		exit_error(game, "Malloc failed in parse_color");
	i = 0;
	while (i < 3)
	{
		rgb[i] = parse_single_rgb(game, parts, parts[i]);
		i++;
	}
	free_split(parts);
	*target = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
}
