/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** free.c
*/

#include "wolf3d.h"

void free_sfml(sfml_t *sfml)
{
    free_music(sfml);
    free_hud(sfml);
    free_player(sfml);
    free_cameras(sfml);
    free_clock(sfml);
    free_window(sfml);
    free(sfml->game);
    sfml->game = NULL;
}
