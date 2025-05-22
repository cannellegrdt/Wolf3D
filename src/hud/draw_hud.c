/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_hud.c
*/

#include "wolf3d.h"

void draw_hud(sfml_t *sfml)
{
    const sfView *current_view = sfRenderWindow_getView(sfml->window);

    sfRenderWindow_setView(sfml->window, sfml->game->cameras->camHUD);
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->stbar, NULL);
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->doom_guy, NULL);
    sfRenderWindow_setView(sfml->window, current_view);
}
