/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_window.c
*/

#include "wolf3d.h"

void init_window(sfml_t *sfml)
{
    sfml->window = sfRenderWindow_create(
        (sfVideoMode){sfml->window_size->width, sfml->window_size->height, 32},
        "Wolf3d", sfResize | sfClose, NULL
    );
    sfRenderWindow_setVerticalSyncEnabled(sfml->window, 1);
    sfRenderWindow_setMouseCursorVisible(sfml->window, 0);
}
