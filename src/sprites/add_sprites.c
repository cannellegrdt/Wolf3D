/*
** EPITECH PROJECT, 2025
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** add_sprites.c
*/

#include "wolf3d.h"

static void resize_sprites_manager(sprites_manager_t *manager)
{
    sprite_t *new_sprites;

    manager->capacity *= 2;
    new_sprites = salloc(sizeof(sprite_t) * manager->capacity);
    memcpy(new_sprites, manager->sprites, sizeof(sprite_t) *
        manager->count);
    free(manager->sprites);
    manager->sprites = new_sprites;
}

static void init_sprite(sprite_t *sprite, sprite_params_t params)
{
    sprite->x = params.x;
    sprite->y = params.y;
    sprite->texture_id = params.texture_id;
    sprite->size = params.size;
    sprite->is_visible = 0;
    sprite->distance = 0.0f;
    sprite->angle = 0.0f;
}

void add_sprite(sfml_t *sfml, sprite_params_t params)
{
    sprites_manager_t *manager = sfml->game->sprites;

    if (manager->count >= manager->capacity)
        resize_sprites_manager(manager);
    init_sprite(&manager->sprites[manager->count], params);
    manager->count++;
}
