/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static int	valid_texture(t_img *tex)
{
	if (!tex->addr || tex->width <= 0 || tex->height <= 0)
		return (0);
	if (tex->line_len <= 0 || (tex->bpp != 24 && tex->bpp != 32))
		return (0);
	if (tex->line_len < tex->width * (tex->bpp / 8))
		return (0);
	return (1);
}

static void	load_one_texture(t_game *game, int index)
{
	t_img	*tex;

	if (!game->scene.tex_path[index])
		exit_error(game, "Texture path is missing");
	tex = &game->tex[index];
	tex->ptr = mlx_xpm_file_to_image(game->mlx, game->scene.tex_path[index],
			&tex->width, &tex->height);
	if (!tex->ptr)
		exit_error(game, "Texture image creation failed");
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp,
			&tex->line_len, &tex->endian);
	if (!tex->addr)
		exit_error(game, "Texture image data is unavailable");
	if (!valid_texture(tex))
		exit_error(game, "Unsupported texture image layout");
}

void	init_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		load_one_texture(game, i);
		i++;
	}
}
