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

static int is_enemy_visible(float distance, float relative_angle,
    float half_fov)
{
    if (distance < 0.1f || distance > 1000.0f)
        return 0;
    if (fabs(relative_angle) > half_fov + 0.2f)
        return 0;
    return 1;
}

static void calculate_sprite_scale_and_position(sfml_t *sfml, enemy_t *enemy,
    sfVector2u window_size, float relative_angle)
{
    float distance_proj_plane = (window_size.x / 2.0f) / tan(FOV / 2.0f);
    float screen_x = (window_size.x / 2.0f) +
        (tan(relative_angle) * distance_proj_plane);
    float sprite_scale = (distance_proj_plane / enemy->distance) * 0.525f;
    sfIntRect sprite_rect = sfSprite_getTextureRect(enemy->current->sprite);
    float sprite_width = sprite_rect.width * sprite_scale;
    float sprite_height = sprite_rect.height * sprite_scale;
    float screen_y = (window_size.y / 2.0f) - (sprite_height * 0.215f) +
        sfml->game->player->height_offset;

    screen_x -= sprite_width / 2.0f;
    enemy->screen_x = screen_x;
    enemy->screen_y = screen_y;
    enemy->scale = sprite_scale;
}

static void update_sprite_properties(enemy_t *enemy)
{
    sfSprite_setPosition(enemy->current->sprite,
        (sfVector2f){enemy->screen_x, enemy->screen_y});
    sfSprite_setScale(enemy->current->sprite,
        (sfVector2f){enemy->scale, enemy->scale});
}

static void update_enemy_position(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float distance = sqrt(dx * dx + dy * dy);
    float enemy_angle = atan2(dy, dx);
    float relative_angle = normalize_angle_range(enemy_angle - player->angle);
    float half_fov = FOV / 2.0f;

    enemy->visible = is_enemy_visible(distance, relative_angle, half_fov);
    if (!enemy->visible)
        return;
    enemy->distance = distance;
    calculate_sprite_scale_and_position(sfml, enemy,
        window_size, relative_angle);
    update_sprite_properties(enemy);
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
    static float last_update = 0.0f;

    last_update += sfml->clocks->deltaTime;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (last_update >= GAME_TIC)
            perform_enemy_ia(sfml, sfml->game->enemies[i]);
        update_enemy(sfml, sfml->game->enemies[i]);
    }
    if (last_update >= GAME_TIC)
        last_update = 0.0f;
}
