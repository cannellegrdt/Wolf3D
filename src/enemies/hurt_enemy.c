/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** hurt_enemy.c
*/

#include "wolf3d.h"

void hurt_enemy(enemy_t *enemy)
{
    enemy->hp -= 10;
    if (enemy->hp <= 0) {
        enemy->hp = 0;
        enemy->current = enemy->death;
        enemy->current->anim_timer = 0.0f;
        set_current_frame(enemy->current, 0);
        return;
    }
    enemy->current = enemy->hurt;
    enemy->current->anim_timer = 0.0f;
    set_current_frame(enemy->current, 0);
}
