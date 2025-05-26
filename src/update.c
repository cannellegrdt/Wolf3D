/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update.c
*/

#include "wolf3d.h"

static void update_game_state(sfml_t *sfml)
{
    int alive = 0;
    int i;
    enemy_t *enemy = NULL;

    if (sfml->game->player->hp <= 0) {
        sfml->game->game_substate = GAME_LOSE;
        return;
    }
    for (i = 0; i < NUM_ENEMIES; i++) {
        enemy = sfml->game->enemies[i];
        if ((enemy) && (enemy->hp > 0))
            alive++;
    }
    if (alive == 0) {
        sfml->game->game_substate = GAME_WIN;
        return;
    }
}

void update_game(sfml_t *sfml)
{
    draw(sfml);
    update_hud(sfml);
    update_player(sfml);
    update_enemies(sfml);
    update_particles(sfml);
    update_game_state(sfml);
}

void update(sfml_t *sfml)
{
    update_clock(sfml);
    sfml->update_f(sfml);
    if (sfml->state == MENU)
        update_mouse(sfml);
}
