/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_floor.c
*/

#include "wolf3d.h"

void render_floor(sfml_t *sfml)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    sfRectangleShape *floor = sfRectangleShape_create();

    sfRectangleShape_setSize(floor,
        (sfVector2f){window_size.x, window_size.y / 2});
    sfRectangleShape_setFillColor(floor,
        sfColor_fromRGB(0, 0, 50));
    sfRectangleShape_setPosition(floor,
        (sfVector2f){0, window_size.y / 2});
    sfRenderWindow_drawRectangleShape(sfml->window, floor, NULL);
    sfRectangleShape_destroy(floor);
}
