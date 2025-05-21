/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_hud.c
*/

#include "wolf3d.h"

void draw_hud(sfml_t *sfml)
{
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->stbar, NULL);
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->doom_guy, NULL);
}
