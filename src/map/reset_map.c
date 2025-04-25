/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** reset_map.c
*/

#include "wolf3d.h"

void reset_map(sfml_t *sfml)
{
    for (int i = 1; i < MAP_HEIGHT - 1; i++) {
        for (int j = 1; j < MAP_WIDTH - 1; j++)
            determine_map_content(sfml, i, j, 1);
    }
}
