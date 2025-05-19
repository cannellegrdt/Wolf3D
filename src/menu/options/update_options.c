/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_options.c
*/

#include "wolf3d.h"

void render_options(sfml_t *sfml)
{
    sfRenderWindow_setView(sfml->window, sfml->game->cameras->camMenu);
    sfRenderWindow_drawSprite(sfml->window,
        sfml->menu->options->exit->sprite, NULL);
}

void update_options(sfml_t *sfml)
{
    sfRenderWindow_drawSprite(sfml->window, sfml->menu->bg_sprite, NULL);
    render_color(sfml);
    render_options(sfml);
}
