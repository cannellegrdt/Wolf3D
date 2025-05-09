/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** add_sprites.c
*/

#include "wolf3d.h"

void add_sprite(sfml_t *sfml, float x, float y, int texture_id, float size)
{
    sprites_manager_t *manager = sfml->game->sprites;
    sprite_t *new_sprites;
    sprite_t *sprite;

    if (manager->count >= manager->capacity) {
        manager->capacity *= 2;
        new_sprites = salloc(sizeof(sprite_t) * manager->capacity);
        memcpy(new_sprites, manager->sprites, sizeof(sprite_t) *
        manager->count);
        free(manager->sprites);
        manager->sprites = new_sprites;
    }
    sprite = &manager->sprites[manager->count];
    manager->count++;
    sprite->x = x;
    sprite->y = y;
    sprite->texture_id = texture_id;
    sprite->size = size;
    sprite->is_visible = 0;
    sprite->distance = 0.0f;
    sprite->angle = 0.0f;
}
