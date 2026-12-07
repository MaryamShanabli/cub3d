/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_pixels.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:40:34 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 13:40:34 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"

static void	setup_img(t_img *img, char *addr, int bpp, int endian)
{
	ft_bzero(img, sizeof(*img));
	img->addr = addr;
	img->bpp = bpp;
	img->line_len = (bpp / 8) * 2;
	img->endian = endian;
	img->width = 2;
	img->height = 2;
}

static int	bytes_equal(unsigned char *a, unsigned char *b, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (a[i] != b[i])
			return (0);
		i++;
	}
	return (1);
}

static int	test_32bit(int endian)
{
	t_img			img;
	unsigned char	data[24];
	unsigned char	expected[24];

	ft_bzero(data, sizeof(data));
	ft_bzero(expected, sizeof(expected));
	setup_img(&img, (char *)data, 32, endian);
	img.line_len = 12;
	img_put_pixel(&img, 1, 1, 0x00112233);
	if (endian == 0)
	{
		expected[16] = 0x33;
		expected[17] = 0x22;
		expected[18] = 0x11;
	}
	else
	{
		expected[17] = 0x11;
		expected[18] = 0x22;
		expected[19] = 0x33;
	}
	return (bytes_equal(data, expected, 24));
}

static int	test_bounds(void)
{
	t_img			img;
	unsigned char	data[16];
	int				i;

	i = 0;
	while (i < 16)
		data[i++] = 0x5A;
	setup_img(&img, (char *)data, 32, 0);
	img_put_pixel(&img, -1, 0, 0x00112233);
	img_put_pixel(&img, 0, -1, 0x00112233);
	img_put_pixel(&img, 2, 0, 0x00112233);
	img_put_pixel(&img, 0, 2, 0x00112233);
	img.addr = NULL;
	img_put_pixel(&img, 0, 0, 0x00112233);
	img_put_pixel(NULL, 0, 0, 0x00112233);
	i = 0;
	while (i < 16)
	{
		if (data[i] != 0x5A)
			return (0);
		i++;
	}
	return (1);
}

int	main(void)
{
	if (!test_32bit(0) || !test_32bit(1))
	{
		ft_putendl_fd("32-bit or padded-row pixel test failed", 2);
		return (1);
	}
	if (!test_bounds())
	{
		ft_putendl_fd("Pixel bounds test failed", 2);
		return (1);
	}
	ft_putendl_fd("All pixel tests passed", 1);
	return (0);
}
