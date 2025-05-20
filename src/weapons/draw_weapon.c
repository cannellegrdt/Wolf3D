/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_weapon.c
*/

#include "wolf3d.h"

void draw_weapon(sfml_t *sfml)
{
    if (!sfml->game->player->weapon)
        return;
    sfRenderWindow_drawSprite(sfml->window,
        sfml->game->player->weapon->sheet->sprite, NULL);
}
