/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_floor.c
*/

#include "wolf3d.h"

void render_floor(sfml_t *sfml)
{
    sfTexture *floor_texture = sfTexture_createFromFile(image("floor"),
        NULL);
    sfSprite *floor = sfSprite_create();
    sfVector2u tex_size = sfTexture_getSize(floor_texture);
    sfVector2f scale = {
        (float)WINDOW_WIDTH / tex_size.x,
        (float)(WINDOW_HEIGHT / 2) / tex_size.y
    };

    sfTexture_setSmooth(floor_texture, sfFalse);
    sfSprite_setTexture(floor, floor_texture, sfTrue);
    sfSprite_setScale(floor, scale);
    sfSprite_setPosition(floor, (sfVector2f){0, WINDOW_HEIGHT / 2});
    sfRenderWindow_drawSprite(sfml->window, floor, NULL);
    sfSprite_destroy(floor);
    sfTexture_destroy(floor_texture);
}
