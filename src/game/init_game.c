/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_game.c
*/

#include "wolf3d.h"

void init_game(sfml_t *sfml)
{
    sfml->game = salloc(sizeof(game_t));
    sfml->game->game_substate = NORMAL;
    init_player(sfml);
    init_hud(sfml);
    init_cameras(sfml);
    init_weapons(sfml);
    init_mini_map(sfml);
    load_textures(sfml);
    open_map(sfml, NULL);
    init_enemies(sfml);
    init_sprites(sfml);
    init_particles(sfml);
    sfml->game->rays = salloc(sizeof(ray_t) * NUM_RAYS);
    for (int i = 0; i < NUM_RAYS; i++)
        init_rays(&sfml->game->rays[i]);
    sfml->game->ai_manager = init_enemy_pathfinding();
}
