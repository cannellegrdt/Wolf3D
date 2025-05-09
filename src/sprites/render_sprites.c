/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** render_sprites.c
*/

#include "wolf3d.h"

static void render_sprite(sfml_t *sfml, sprite_t *sprite)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float distance_proj_plane = (window_size.y / 2) / tanf(FOV / 2);
    float sprite_height = (TILE_SIZE * sprite->size / sprite->distance) *
    distance_proj_plane;
    float sprite_width = sprite_height;
    float sprite_screen_x = window_size.x / 2 + tanf(sprite->angle) *
    distance_proj_plane;
    float sprite_left = sprite_screen_x - sprite_width / 2;
    float sprite_top = window_size.y / 2 - sprite_height / 2 +
    sfml->game->player->bob_offset;
    sfRectangleShape *sprite_shape = sfRectangleShape_create();
    float brightness = 1.0f / (1.0f + sprite->distance * 0.002f);

    sfRectangleShape_setSize(sprite_shape, (sfVector2f){sprite_width,
        sprite_height});
    sfRectangleShape_setPosition(sprite_shape, (sfVector2f){sprite_left,
        sprite_top});
    sfRectangleShape_setFillColor(sprite_shape, sfColor_fromRGB(255 *
        brightness, 255 * brightness, 255 * brightness));
    sfRenderWindow_drawRectangleShape(sfml->window, sprite_shape, NULL);
    sfRectangleShape_destroy(sprite_shape);
}

void render_sprites(sfml_t *sfml)
{
    sprites_manager_t *manager = sfml->game->sprites;
    sprite_t *sprite;

    find_visible_sprites(sfml);
    for (int i = 0; i < manager->count; i++) {
        sprite = &manager->sprites[i];
        if (sprite->is_visible)
            render_sprite(sfml, sprite);
    }
}
