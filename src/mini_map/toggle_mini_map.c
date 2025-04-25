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

    if (sfml->game->substate == NORMAL) {
        sfml->game->substate = MINI_MAP;
        sfView_setSize(sfml->game->cameras->camGame,
            (sfVector2f){window_size.x, window_size.y});
    } else {
        sfml->game->substate = NORMAL;
        sfView_setSize(sfml->game->cameras->camGame,
            (sfVector2f){window_size.x, window_size.y});
        sfView_setCenter(sfml->game->cameras->camGame,
            (sfVector2f){window_size.x / 2,
                (window_size.y / 2) +
                sfSprite_getScale(sfml->game->hud->stbar).y + PLAYER_HEIGHT});
    }
}
