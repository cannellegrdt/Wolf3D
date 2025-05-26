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

static int is_enemy_visible(sfml_t *sfml, enemy_t *enemy, float distance,
    float relative_angle, int enemy_id)
{
    enemy_visibility_t visibility;

    if (distance < 0.1f || distance > 500.0f)
        return 0;
    if (fabs(relative_angle) > (FOV / 2.0f) + 0.2f)
        return 0;
    visibility = get_enemy_visibility(sfml, enemy, enemy_id);
    return visibility.slice_count > 0;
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

static void update_enemy_position(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float distance = sqrt(dx * dx + dy * dy);
    float enemy_angle = atan2(dy, dx);
    float angle = normalize_angle_range(enemy_angle - player->angle);
    sfColor current_color;

    enemy->visible = is_enemy_visible(sfml, enemy, distance, angle, enemy_id);
    if (!enemy->visible)
        return;
    enemy->distance = distance;
    calculate_sprite_scale_and_position(sfml, enemy, window_size, angle);
    update_sprite_properties(enemy);
    current_color = sfSprite_getColor(enemy->current->sprite);
    current_color.a = 255;
    sfSprite_setColor(enemy->current->sprite, current_color);
}

void update_enemy(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    update_enemy_position(sfml, enemy, enemy_id);
    if (enemy->current == enemy->death &&
        enemy->current->current_frame == enemy->current->frames - 1)
        return;
    enemy->current->anim_timer += sfml->clocks->deltaTime;
    if (enemy->current->anim_timer >= FRAME_DURATION) {
        enemy->current->anim_timer -= FRAME_DURATION;
        if (enemy->hp <= 0) {
            handle_enemy_death(enemy);
            return;
        }
        update_enemy_anims(enemy);
        enemy_grunt(sfml, enemy);
    }
}

static void update_enemy_position_with_id(sfml_t *sfml, enemy_t *enemy,
    int enemy_id)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float distance = sqrt(dx * dx + dy * dy);
    float enemy_angle = atan2(dy, dx);
    float angle = normalize_angle_range(enemy_angle - player->angle);
    sfColor current_color;

    enemy->visible = is_enemy_visible(sfml, enemy, distance, angle, enemy_id);
    if (!enemy->visible)
        return;
    enemy->distance = distance;
    calculate_sprite_scale_and_position(sfml, enemy, window_size, angle);
    update_sprite_properties(enemy);
    current_color = sfSprite_getColor(enemy->current->sprite);
    current_color.a = 255;
    sfSprite_setColor(enemy->current->sprite, current_color);
}

void update_enemies(sfml_t *sfml)
{
    static float last_update = 0.0f;

    last_update += sfml->clocks->deltaTime;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (last_update >= GAME_TIC)
            perform_enemy_ia(sfml, sfml->game->enemies[i]);
        update_enemy_position(sfml, sfml->game->enemies[i], i);
        update_enemy(sfml, sfml->game->enemies[i], i);
    }
    if (last_update >= GAME_TIC)
        last_update = 0.0f;
}
