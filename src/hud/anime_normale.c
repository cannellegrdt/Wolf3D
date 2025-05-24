/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** normal_anim.c
*/

#include "wolf3d.h"

void update_normal_anim(sfml_t *sfml, int row, float anim_speed)
{
    int frame = sfml->game->hud->doomguy_anim_frame;
    sfClock *clock = sfml->game->hud->doomguy_anim_clock;
    float elapsed = sfTime_asSeconds(sfClock_getElapsedTime(clock));

    if (elapsed > anim_speed) {
        if (row < 5)
            sfml->game->hud->doomguy_anim_frame = (frame + 1) % 3;
        else
            sfml->game->hud->doomguy_anim_frame = 0;
        sfClock_restart(clock);
    }
}
