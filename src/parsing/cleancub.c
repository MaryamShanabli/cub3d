/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleancub.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:17:54 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/05 22:06:51 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "././cub3d.h"

void free_scene(t_scene * scene)
{
    int i;

    i = 0;
    if(!scene)
        return ;
    while(i < 4)
    {
        if(scene -> tex_path[i])
            free(scene ->tex_path[i]);
        scene -> tex_path[i] = NULL;
        i++;     
    }
    if(scene -> map.grid)
    {
        i = 0;
        while(scene -> map.grid[i])
            free(scene -> map.grid[i++]);
        free(scene -> map.grid);
        scene -> map.grid = NULL;
    }
    if(scene -> curr_line)
        free(scene -> curr_line);
    if(scene -> fd >= 0)
        close(scene -> fd);        
}
void free_engine(t_game *game)
{
    (void)game;
}

void free_all(t_game *game) 
{
    if(!game)
        return ;
    free_scene(&game ->scene);
    free_engine(game);;
}
void exit_error(t_game *game, char *msg)
{
    free_all(game);
    ft_putendl_fd("Error",2);
    if(msg)
        ft_putendl_fd(msg,2);
    exit(1);
}
void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}