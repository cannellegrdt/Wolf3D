/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** reset_game.c
*/

#include "wolf3d.h"

void reset_game(sfml_t *sfml)
{
    free_cameras(sfml);
    free_player(sfml);
    free_hud(sfml);
    free_mini_map(sfml);
    free_textures(sfml);
    free_sprites(sfml);
    for (int i = 0; i < NUM_RAYS; i++)
        init_rays(&sfml->game->rays[i]);
    free(sfml->game->rays);
    sfml->game->rays = NULL;
    init_hud(sfml);
    init_cameras(sfml);
    init_player(sfml);
    init_mini_map(sfml);
    load_textures(sfml);
    init_sprites(sfml);
    sfml->game->rays = salloc(sizeof(ray_t) * NUM_RAYS);
    for (int i = 0; i < NUM_RAYS; i++)
        init_rays(&sfml->game->rays[i]);
    init_map(sfml, NULL);
}
