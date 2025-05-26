/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** hurt_enemy.c
*/

#include "wolf3d.h"

static char *get_enemy_death_sound(int type)
{
    switch (type) {
        case IMP:
            return "imp_death";
        default:
            return "zombie_death";
    }
}

static char *get_enemy_pain_sound(int type)
{
    switch (type) {
        case IMP:
            return "imp_pain";
        default:
            return "zombie_pain";
    }
}

void hurt_enemy(sfml_t *sfml, enemy_t *enemy)
{
    enemy->hp -= 10;
    if (enemy->hp <= 0) {
        enemy->hp = 0;
        sfml->game->player->frags++;
        play_sound(sfml, get_enemy_death_sound(enemy->type), 75);
        enemy->current = enemy->death;
        enemy->current->anim_timer = 0.0f;
        set_current_frame(enemy->current, 0);
        return;
    }
    play_sound(sfml, get_enemy_pain_sound(enemy->type), 75);
    enemy->current = enemy->hurt;
    enemy->current->anim_timer = 0.0f;
    set_current_frame(enemy->current, 0);
}
