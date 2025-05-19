/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** free_options.c
*/

#include "wolf3d.h"

void free_options(sfml_t *sfml)
{
    if (!sfml->menu->options->exit)
        return;
    if (sfml->menu->options->exit->texture) {
        sfTexture_destroy(sfml->menu->options->exit->texture);
        sfml->menu->options->exit->texture = NULL;
    }
    if (sfml->menu->options->exit->sprite) {
        sfSprite_destroy(sfml->menu->options->exit->sprite);
        sfml->menu->options->exit->sprite = NULL;
    }
    free(sfml->menu->options->exit);
    free(sfml->menu->options);
}
