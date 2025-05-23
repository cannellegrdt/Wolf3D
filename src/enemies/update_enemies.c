/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_enemies.c
*/

#include "wolf3d.h"

static void handle_enemy_death(enemy_t *enemy)
{
    if (enemy->current != enemy->death) {
        enemy->current = enemy->death;
        enemy->current->anim_timer = 0.0f;
        set_current_frame(enemy->current, 0);
    } else {
        set_current_frame(enemy->current,
            enemy->current->current_frame + 1);
    }
}

static void update_enemy_position(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = player->x - enemy->x;
    float dy = player->y - enemy->y;
    float distance = sqrt(dx * dx + dy * dy);
    float relative_angle = normalize_angle(atan2(dy, dx) - player->angle);
    float distance_proj_plane = (window_size.x / 2.0f) / tan(FOV / 2.0f);
    float screen_x = (window_size.x / 2.0f) +
        (tan(relative_angle) * distance_proj_plane);
    float screen_y = (window_size.y / 2.0f) +
        (distance_proj_plane / distance);

    enemy->x = screen_x;
    enemy->y = screen_y - sfml->game->player->height_offset;
    sfSprite_setPosition(enemy->current->sprite,
        (sfVector2f){enemy->x, enemy->y});
}

void update_enemy(sfml_t *sfml, enemy_t *enemy)
{
    if (!enemy || (enemy->current == enemy->death &&
        enemy->current->current_frame == enemy->current->frames - 1))
        return;
    update_enemy_position(sfml, enemy);
    enemy->current->anim_timer += sfml->clocks->deltaTime;
    if (enemy->current->anim_timer >= FRAME_DURATION) {
        enemy->current->anim_timer -= FRAME_DURATION;
        if (enemy->hp <= 0) {
            handle_enemy_death(enemy);
            return;
        }
        set_current_frame(enemy->current,
            (enemy->current->current_frame == enemy->current->frames - 1) ? 0
                : enemy->current->current_frame + 1);
    }
}

void update_enemies(sfml_t *sfml)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        update_enemy(sfml, sfml->game->enemies[i]);
    }
}
