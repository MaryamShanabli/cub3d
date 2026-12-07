/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_raycast.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshanabl <mshanabl@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*   Updated: 2026/12/02 14:58:54 by mshanabl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dev.h"
#include <math.h>

static void	setup_game(t_game *game, char **grid, char *middle, char spawn)
{
	ft_bzero(game, sizeof(*game));
	grid[0] = "111111111";
	grid[1] = "100000001";
	middle[4] = spawn;
	grid[2] = middle;
	grid[3] = "100000001";
	grid[4] = "111111111";
	grid[5] = NULL;
	game->scene.map.grid = grid;
	game->scene.map.width = 9;
	game->scene.map.height = 5;
	game->scene.spawn_x = 4;
	game->scene.spawn_y = 2;
	game->scene.spawn_dir = spawn;
	game->frame.width = 800;
	game->frame.height = 600;
}

static int	projection_ok(t_ray *ray, double expected_distance)
{
	int	expected_height;

	if (fabs(ray->perp_dist - expected_distance) > 0.000001)
		return (0);
	project_wall(ray, 600);
	expected_height = (int)(600.0 / expected_distance);
	if (ray->line_height != expected_height)
		return (0);
	if (ray->draw_start != 300 - expected_height / 2)
		return (0);
	if (ray->draw_end != 300 + expected_height / 2)
		return (0);
	return (1);
}

static int	test_ray(char spawn, int side, double distance, int x)
{
	t_game	game;
	t_ray	ray;
	char	*grid[6];
	char	middle[10] = "1000N0001";

	setup_game(&game, grid, middle, spawn);
	if (!init_player(&game))
		return (0);
	if (!cast_ray(&game, x, &ray))
		return (0);
	if (ray_wall_side(&ray) != side)
		return (0);
	if (spawn == 'N' && x == 0 && (ray.map_x != 3 || ray.map_y != 0))
		return (0);
	return (projection_ok(&ray, distance));
}

static int	test_safety(void)
{
	t_game	game;
	t_ray	ray;
	char	*grid[6];
	char	middle[10] = "1000N0001";
	int		i;

	setup_game(&game, grid, middle, 'N');
	if (cast_ray(NULL, 400, &ray) || cast_ray(&game, -1, &ray))
		return (0);
	if (!init_player(&game))
		return (0);
	i = 0;
	while (i < 5)
		grid[i++] = "000000000";
	if (cast_ray(&game, 400, &ray))
		return (0);
	ft_bzero(&ray, sizeof(ray));
	ray.perp_dist = 0.000001;
	project_wall(&ray, 600);
	if (ray.draw_start != 0 || ray.draw_end != 599)
		return (0);
	return (1);
}

int	main(void)
{
	if (!test_ray('N', SOUTH, 1.5, 400)
		|| !test_ray('S', NORTH, 1.5, 400)
		|| !test_ray('W', EAST, 3.5, 400)
		|| !test_ray('E', WEST, 3.5, 400)
		|| !test_ray('N', SOUTH, 1.5, 0))
	{
		ft_putendl_fd("DDA distance or wall-side test failed", 2);
		return (1);
	}
	if (!test_safety())
	{
		ft_putendl_fd("Raycasting safety test failed", 2);
		return (1);
	}
	ft_putendl_fd("All raycasting tests passed", 1);
	return (0);
}
