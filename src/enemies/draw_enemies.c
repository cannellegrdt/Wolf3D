/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_enemies.c
*/

#include "wolf3d.h"

void draw_enemies(sfml_t *sfml)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        sfRenderWindow_drawSprite(sfml->window,
            sfml->game->enemies[i]->current->sprite, NULL);
    }
}
