/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** free_hud.c
*/

#include "wolf3d.h"

void free_hud(sfml_t *sfml)
{
    if (!sfml->game->hud)
        return;
    if (sfml->game->hud->doom_guy) {
        sfSprite_destroy(sfml->game->hud->doom_guy);
        sfml->game->hud->doom_guy = NULL;
    }
    if (sfml->game->hud->stbar) {
        sfSprite_destroy(sfml->game->hud->stbar);
        sfml->game->hud->stbar = NULL;
    }
    if (sfml->game->hud->doom_guy_texture) {
        sfTexture_destroy(sfml->game->hud->doom_guy_texture);
        sfml->game->hud->doom_guy_texture = NULL;
    }
    if (sfml->game->hud->stbar_texture) {
        sfTexture_destroy(sfml->game->hud->stbar_texture);
        sfml->game->hud->stbar_texture = NULL;
    }
    free(sfml->game->hud);
    sfml->game->hud = NULL;
}
