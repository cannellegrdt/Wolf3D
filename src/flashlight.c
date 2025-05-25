/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** flashlight.c
*/

#include "wolf3d.h"

void toggle_flashlight(sfml_t *sfml)
{
    if (!sfml->game->player)
        return;
    sfml->game->player->flashlight_active =
        !sfml->game->player->flashlight_active;
    play_sound(sfml, "menu_select", 30);
}

float apply_flashlight(sfml_t *sfml, float world_x,
    float world_y, float brightness)
{
    player_t *player = sfml->game->player;
    float dx;
    float dy;
    float distance;

    if (!player->flashlight_active)
        return brightness * 0.5f;
    dx = world_x - (player->x + cos(player->angle) * LIGHT_CENTER_DISTANCE);
    dy = world_y - (player->y + sin(player->angle) * LIGHT_CENTER_DISTANCE);
    distance = sqrtf(dx * dx + dy * dy);
    if (distance <= LIGHT_RADIUS) {
        if (distance < LIGHT_RADIUS * 0.7f)
            return brightness * 1.0f;
        else
            return brightness * (1.0f - (((distance - LIGHT_RADIUS * 0.7f) /
            (LIGHT_RADIUS * 0.3f)) * 0.7f));
    } else
        return brightness * 0.3f;
}
