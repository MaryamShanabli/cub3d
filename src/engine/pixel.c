/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:40:34 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

static int	pixel_is_valid(const t_img *img, int x, int y)
{
	if (!img || !img->addr)
		return (0);
	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return (0);
	if (img->line_len <= 0 || img->bpp < 8 || img->bpp > 32)
		return (0);
	if (img->bpp % 8 != 0)
		return (0);
	return (1);
}

void	img_put_pixel(t_img *img, int x, int y, int color)
{
	unsigned char	*dst;
	unsigned int	pixel;
	int				bytes;
	int				i;

	if (!pixel_is_valid(img, x, y))
		return ;
	bytes = img->bpp / 8;
	if (x * bytes + bytes > img->line_len)
		return ;
	dst = (unsigned char *)img->addr + y * img->line_len + x * bytes;
	pixel = (unsigned int)color;
	i = 0;
	while (i < bytes)
	{
		if (img->endian == 0)
			dst[i] = (pixel >> (i * 8)) & 0xFF;
		else
			dst[i] = (pixel >> ((bytes - i - 1) * 8)) & 0xFF;
		i++;
	}
}

int	texture_pixel(const t_img *img, int x, int y)
{
	const unsigned char	*src;
	unsigned int		color;
	int					bytes;
	int					i;

	if (!pixel_is_valid(img, x, y))
		return (0);
	bytes = img->bpp / 8;
	if (x * bytes + bytes > img->line_len)
		return (0);
	src = (const unsigned char *)img->addr + y * img->line_len + x * bytes;
	color = 0;
	i = 0;
	while (i < bytes)
	{
		if (img->endian == 0)
			color |= (unsigned int)src[i] << (i * 8);
		else
			color |= (unsigned int)src[i] << ((bytes - i - 1) * 8);
		i++;
	}
	return ((int)(color & 0x00FFFFFF));
}
