/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** toggle_mini_map.c
*/

#include "wolf3d.h"

void toggle_mini_map(sfml_t *sfml)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float zoom_factor = 1.25f;
    float view_width = (MAP_WIDTH * TILE_SIZE) * zoom_factor;
    float view_height = (MAP_HEIGHT * TILE_SIZE) * zoom_factor;

    if (sfml->game->substate == NORMAL) {
        sfml->game->substate = MINI_MAP;
        if (view_width / view_height > window_size.x / window_size.y)
            view_height = view_width * window_size.y / window_size.x;
        else
            view_width = view_height * window_size.x / window_size.y;
        sfView_setSize(sfml->game->cameras->camHUD,
            (sfVector2f){view_width, view_height});
    } else {
        sfml->game->substate = NORMAL;
        sfView_setCenter(sfml->game->cameras->camHUD,
            (sfVector2f){window_size.x / 2, window_size.y / 2});
        sfView_setSize(sfml->game->cameras->camHUD,
            (sfVector2f){window_size.x, window_size.y});
    }
}
