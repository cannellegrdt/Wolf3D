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
    for (int i = 0; i < NUM_RAYS; i++)
        init_rays(&sfml->game->rays[i]);
    free(sfml->game->rays);
    sfml->game->rays = NULL;
    init_hud(sfml);
    init_cameras(sfml);
    init_player(sfml);
    sfml->game->player->weapon =
        (sfml->game->weapons) ? sfml->game->weapons[PISTOL] : NULL;
    set_current_frame(sfml->game->player->weapon->sheet, 0);
    sfml->game->player->weapon->shooting = 0;
    sfml->game->player->weapon->anim_timer = 0.0f;
    sfml->game->rays = salloc(sizeof(ray_t) * NUM_RAYS);
    for (int i = 0; i < NUM_RAYS; i++)
        init_rays(&sfml->game->rays[i]);
    init_map(sfml, NULL);
}
