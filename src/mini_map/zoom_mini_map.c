/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** zoom_mini_map.c
*/

#include "wolf3d.h"

static void zoom_in(sfml_t *sfml)
{
    sfVector2f prev_size = sfView_getSize(sfml->game->cameras->camHUD);
    float zoom_factor = 0.9f;

    sfView_setSize(sfml->game->cameras->camHUD,
        (sfVector2f){prev_size.x * zoom_factor, prev_size.y * zoom_factor});
}

static void zoom_out(sfml_t *sfml)
{
    sfVector2f prev_size = sfView_getSize(sfml->game->cameras->camHUD);
    float zoom_factor = 1.1f;

    sfView_setSize(sfml->game->cameras->camHUD,
        (sfVector2f){prev_size.x * zoom_factor, prev_size.y * zoom_factor});
}

void mini_map_zoom(sfml_t *sfml)
{
    sfVector2f current_size;
    float min_zoom = TILE_SIZE * 2.0f;
    float max_zoom = MAP_WIDTH * TILE_SIZE * 3.0f;

    if (sfml->game->substate != MINI_MAP)
        return;
    current_size = sfView_getSize(sfml->game->cameras->camHUD);
    if (sfml->event.mouseWheelScroll.delta > 0 && current_size.x > min_zoom)
        zoom_in(sfml);
    if (sfml->event.mouseWheelScroll.delta < 0 && current_size.x < max_zoom)
        zoom_out(sfml);
}
