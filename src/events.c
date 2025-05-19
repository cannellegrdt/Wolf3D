/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** events.c
*/

#include "wolf3d.h"

void events(sfml_t *sfml)
{
    if (sfml->event.type == sfEvtClosed)
        sfRenderWindow_close(sfml->window);
    sfml->events_func(sfml);
}
