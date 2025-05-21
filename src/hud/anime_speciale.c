/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** special_anim.c
*/

#include "wolf3d.h"

static void reset_special_anim(sfml_t *sfml, int *special_mode,
    sfClock *special_clock)
{
    *special_mode = 0;
    sfClock_restart(special_clock);
    sfml->game->hud->doomguy_anim_frame = 0;
}

void update_special_anim(sfml_t *sfml, int *special_mode,
    sfClock *special_clock)
{
    int frame = sfml->game->hud->doomguy_anim_frame;
    float elapsed = sfTime_asSeconds(sfClock_getElapsedTime(special_clock));

    if (elapsed < 1.0f && frame == 2) {
        sfml->game->hud->doomguy_anim_frame = 2;
    } else if (elapsed < 2.0f && elapsed >= 1.0f) {
        sfml->game->hud->doomguy_anim_frame = 1;
    } else
        reset_special_anim(sfml, special_mode, special_clock);
}
