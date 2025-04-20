/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init.c
*/

#include "wolf3d.h"

void init_sfml(sfml_t *sfml)
{
    srand(time(NULL));
    sfml->game = salloc(sizeof(game_t));
    init_clock(sfml);
    init_window(sfml);
    init_hud(sfml);
    init_cameras(sfml);
    init_map(sfml);
    init_player(sfml);
    init_music(sfml);
}
