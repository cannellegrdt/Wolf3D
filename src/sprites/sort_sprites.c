/*
** EPITECH PROJECT, 2025
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** sort_sprites.c
*/

#include "wolf3d.h"

static int compare_sprites(const void *a, const void *b)
{
    sprite_t *sprite_a = (sprite_t *)a;
    sprite_t *sprite_b = (sprite_t *)b;

    if (sprite_a->distance > sprite_b->distance)
        return -1;
    if (sprite_a->distance < sprite_b->distance)
        return 1;
    return 0;
}

void sort_sprites_by_distance(sfml_t *sfml)
{
    sprites_manager_t *manager = sfml->game->sprites;

    qsort(manager->sprites, manager->count, sizeof(sprite_t), compare_sprites);
}
