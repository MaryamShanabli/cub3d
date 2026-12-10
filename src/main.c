/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helfayez <helfayez@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 16:21:24 by helfayez          #+#    #+#             */
/*   Updated: 2026/12/05 22:05:25 by helfayez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./cub3d.h"
int main(int argc, char **argv)
{
    t_game game;
    ft_bzero(&game, sizeof(t_game));
    if(argc != 2)
        exit_error(NULL, "invalid number of arg");
    if(!check_cub(argv[1]))
        exit_error(NULL, "map file must have .cub");
    init_scene(&game.scene);
    parse_cub_file(argv[1], &game);
    engine_start(&game);
    free_all(&game);
    return(0);
}
