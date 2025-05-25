/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** line_of_sight.c
*/

#include "wolf3d.h"

int has_clear_line_of_sight(sfml_t *sfml, line_t line)
{
    float dx = line.x2 - line.x1;
    float dy = line.y2 - line.y1;
    float distance = sqrt(dx * dx + dy * dy);
    int steps;
    float current_x = line.x1;
    float current_y = line.y1;

    if (distance < 1.0f)
        return 1;
    steps = (int)(distance / (TILE_SIZE / 4.0f));
    for (int i = 0; i <= steps; i++) {
        if (is_wall(sfml, current_x, current_y))
            return 0;
        current_x += dx / steps;
        current_y += dy / steps;
    }
    return 1;
}

static int has_clean_line(sfml_t *sfml, player_t *player, enemy_t *enemy)
{
    float offset = TILE_SIZE / 4.0f;
    line_t lines[5] = {
        {player->x, player->y, enemy->world_x, enemy->world_y},
        {player->x, player->y, enemy->world_x - offset,
            enemy->world_y - offset},
        {player->x, player->y, enemy->world_x + offset,
            enemy->world_y - offset},
        {player->x, player->y, enemy->world_x - offset,
            enemy->world_y + offset},
        {player->x, player->y, enemy->world_x + offset,
            enemy->world_y + offset}
    };

    for (int i = 0; i < 5; i++) {
        if (has_clear_line_of_sight(sfml, lines[i]))
            return 1;
    }
    return 0;
}

int is_enemy_visible_with_walls(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float distance = sqrt(dx * dx + dy * dy);
    float relative_angle = normalize_angle_range(atan2(dy, dx) -
        player->angle);

    if (distance < 0.1f || distance > 500.0f)
        return 0;
    if (fabs(relative_angle) > (FOV / 2.0f) + 0.2f)
        return 0;
    if (enemy->hp <= 0) {
        if (has_clean_line(sfml, player, enemy))
            return 1;
        return 0;
    } else
        return has_clear_line_of_sight(sfml, (line_t){player->x, player->y,
            enemy->world_x, enemy->world_y});
}

float calculate_enemy_visibility_percentage(sfml_t *sfml, enemy_t *enemy)
{
    float offset = TILE_SIZE / 4.0f;
    int visible_points = 0;
    float check_points[][2] = {
        {enemy->world_x, enemy->world_y},
        {enemy->world_x - offset, enemy->world_y - offset},
        {enemy->world_x, enemy->world_y - offset},
        {enemy->world_x + offset, enemy->world_y - offset},
        {enemy->world_x - offset, enemy->world_y},
        {enemy->world_x + offset, enemy->world_y},
        {enemy->world_x - offset, enemy->world_y + offset},
        {enemy->world_x, enemy->world_y + offset},
        {enemy->world_x + offset, enemy->world_y + offset}
    };

    for (int i = 0; i < 9; i++) {
        if (has_clear_line_of_sight(sfml, (line_t){sfml->game->player->x,
        sfml->game->player->y, check_points[i][0], check_points[i][1]}))
            visible_points++;
    }
    return (float)visible_points / 9;
}
