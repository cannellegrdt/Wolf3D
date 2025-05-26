/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** perform_enemy_ia.c
*/

#include "wolf3d.h"

static int try_moving_diagonally(sfml_t *sfml, enemy_t *enemy,
    float target_dx, float target_dy)
{
    float new_x;
    float new_y;
    float angles[] = {0.5f, -0.5f, 1.0f, -1.0f, 1.5f, -1.5f, 2.0f, -2.0f};
    float angle;

    for (int i = 0; i < 8; i++) {
        angle = angles[i];
        new_x = enemy->world_x +
            (target_dx * cos(angle) - target_dy * sin(angle)) * ENEMY_SPEED;
        new_y = enemy->world_y +
            (target_dx * sin(angle) + target_dy * cos(angle)) * ENEMY_SPEED;
        if (!will_collide_with_wall(sfml, new_x, new_y)) {
            enemy->world_x = new_x;
            enemy->world_y = new_y;
            enemy->x = enemy->world_x;
            enemy->y = enemy->world_y;
            return 1;
        }
    }
    return 0;
}

static int try_moving_vertically(sfml_t *sfml, enemy_t *enemy, float target_dy)
{
    float new_x = enemy->world_x;
    float new_y = enemy->world_y + target_dy * ENEMY_SPEED;

    if (!will_collide_with_wall(sfml, new_x, new_y)) {
        enemy->world_y = new_y;
        enemy->y = enemy->world_y;
        return 1;
    }
    return 0;
}

static void try_alternative_movement(sfml_t *sfml, enemy_t *enemy,
    float target_dx, float target_dy)
{
    float new_x = enemy->world_x + target_dx * ENEMY_SPEED;
    float new_y = enemy->world_y;

    if (!will_collide_with_wall(sfml, new_x, new_y)) {
        enemy->world_x = new_x;
        enemy->x = enemy->world_x;
        return;
    }
    if (try_moving_vertically(sfml, enemy, target_dy))
        return;
    if (try_moving_diagonally(sfml, enemy, target_dx, target_dy))
        return;
}

void move_towards_player(sfml_t *sfml, enemy_t *enemy)
{
    float dx = sfml->game->player->x - enemy->world_x;
    float dy = sfml->game->player->y - enemy->world_y;
    float distance = sqrt(dx * dx + dy * dy);
    float new_x;
    float new_y;

    if (distance <= 20)
        return;
    dx /= distance;
    dy /= distance;
    new_x = enemy->world_x + dx * ENEMY_SPEED;
    new_y = enemy->world_y + dy * ENEMY_SPEED;
    if (!will_collide_with_wall(sfml, new_x, new_y)) {
        enemy->world_x = new_x;
        enemy->world_y = new_y;
        enemy->x = enemy->world_x;
        enemy->y = enemy->world_y;
    } else
        try_alternative_movement(sfml, enemy, dx, dy);
}

static int enemy_can_see_player(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    float dx = player->x - enemy->world_x;
    float dy = player->y - enemy->world_y;
    float distance = sqrt(dx * dx + dy * dy);

    if (distance > 300.0f)
        return 0;
    return has_clear_line_of_sight(sfml, (line_t){enemy->world_x,
        enemy->world_y, player->x, player->y});
}

void perform_enemy_ia(sfml_t *sfml, enemy_t *enemy)
{
    if (enemy->hp <= 0 || enemy->current == enemy->hurt)
        return;
    if (enemy->current == enemy->shoot) {
        handle_enemy_attack(sfml, enemy);
        return;
    }
    if (enemy_can_see_player(sfml, enemy)) {
        attack_player(sfml, enemy);
        if (enemy->current == enemy->walk)
            move_towards_player(sfml, enemy);
    }
}
