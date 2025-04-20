/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_cameras.c
*/

#include "wolf3d.h"

void init_cameras(sfml_t *sfml)
{
    sfml->game->cameras = salloc(sizeof(cameras_t));
    sfml->game->cameras->camGame = sfView_create();
    sfView_setSize(sfml->game->cameras->camGame,
        (sfVector2f){WINDOW_WIDTH, WINDOW_HEIGHT});
    sfView_setCenter(sfml->game->cameras->camGame,
        (sfVector2f){WINDOW_WIDTH / 2,
            (WINDOW_HEIGHT / 2) + PLAYER_HEIGHT});
    sfml->game->cameras->camHUD = sfView_create();
    sfView_setSize(sfml->game->cameras->camHUD,
        (sfVector2f){WINDOW_WIDTH, WINDOW_HEIGHT});
    sfView_setCenter(sfml->game->cameras->camHUD,
        (sfVector2f){WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2});
}
