/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update.c
*/

#include "wolf3d.h"

void update(sfml_t *sfml)
{
    update_clock(sfml);
    sfml->update_f(sfml);
    update_particles(sfml);
    if (sfml->state == MENU)
        update_mouse(sfml);
}
