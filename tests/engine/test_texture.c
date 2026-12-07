/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 16:07:30 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

static int	test_pixel_read(void)
{
	t_img			img;
	unsigned char	little[4] = {0x33, 0x22, 0x11, 0x00};
	unsigned char	big[4] = {0x00, 0x11, 0x22, 0x33};

	ft_bzero(&img, sizeof(img));
	img.bpp = 32;
	img.line_len = 4;
	img.width = 1;
	img.height = 1;
	img.addr = (char *)little;
	img.endian = 0;
	if (texture_pixel(&img, 0, 0) != 0x00112233)
		return (0);
	img.addr = (char *)big;
	img.endian = 1;
	if (texture_pixel(&img, 0, 0) != 0x00112233)
		return (0);
	if (texture_pixel(&img, 1, 0) != 0)
		return (0);
	return (1);
}

static void	setup_images(t_game *game, t_img *tex, unsigned char *frame,
		unsigned char *pixels)
{
	ft_bzero(game, sizeof(*game));
	ft_bzero(tex, sizeof(*tex));
	ft_bzero(frame, 16);
	ft_bzero(pixels, 16);
	game->frame.addr = (char *)frame;
	game->frame.bpp = 32;
	game->frame.line_len = 4;
	game->frame.width = 1;
	game->frame.height = 4;
	game->player.pos_x = 1.25;
	tex->addr = (char *)pixels;
	tex->bpp = 32;
	tex->line_len = 8;
	tex->width = 2;
	tex->height = 2;
	img_put_pixel(tex, 1, 0, 0x00445566);
	img_put_pixel(tex, 1, 1, 0x00AABBCC);
	game->tex[SOUTH] = *tex;
}

static void	setup_ray(t_ray *ray, int line_height)
{
	ft_bzero(ray, sizeof(*ray));
	ray->side = 1;
	ray->dir_y = -1.0;
	ray->perp_dist = 1.0;
	ray->line_height = line_height;
	ray->draw_start = 0;
	ray->draw_end = 3;
}

static int	check_wall(int line_height)
{
	t_game			game;
	t_img			tex;
	t_ray			ray;
	unsigned char	frame[16];
	unsigned char	pixels[16];

	setup_images(&game, &tex, frame, pixels);
	setup_ray(&ray, line_height);
	draw_wall(&game, 0, &ray);
	if (texture_pixel(&game.frame, 0, 0) != 0x00445566
		|| texture_pixel(&game.frame, 0, 1) != 0x00445566
		|| texture_pixel(&game.frame, 0, 2) != 0x00AABBCC
		|| texture_pixel(&game.frame, 0, 3) != 0x00AABBCC)
		return (0);
	return (1);
}

int	main(void)
{
	if (!test_pixel_read())
	{
		ft_putendl_fd("Texture pixel reading test failed", 2);
		return (1);
	}
	if (!check_wall(4) || !check_wall(8))
	{
		ft_putendl_fd("Texture coordinate or sampling test failed", 2);
		return (1);
	}
	ft_putendl_fd("All texture tests passed", 1);
	return (0);
}
