/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_enemies.c
*/

#include "wolf3d.h"

void draw_enemies(sfml_t *sfml)
{
    update_visibility_frame(sfml);
    draw_enemies_with_precise_occlusion(sfml);
}
