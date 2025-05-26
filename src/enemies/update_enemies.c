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
    } else
        set_current_frame(enemy->current,
            enemy->current->current_frame + 1);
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

static sfColor fetch_current_color(enemy_t *enemy, sfml_t *sfml,
    float distance)
{
    sfColor current_color = sfSprite_getColor(enemy->current->sprite);
    float final_brightness = apply_flashlight(sfml, enemy->world_x,
        enemy->world_y, (1.0f / (1.0f + distance * 0.004f)));

    current_color.r = (sfUint8)(255 * final_brightness);
    current_color.g = (sfUint8)(255 * final_brightness);
    current_color.b = (sfUint8)(255 * final_brightness);
    current_color.a = 255;
    return current_color;
}

static void update_enemy_position(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float dist = sqrt(dx * dx + dy * dy);
    float angle = normalize_angle_range(atan2(dy, dx) - player->angle);
    enemy_visibility_t visibility;

    enemy->visible = 0;
    if (dist >= 0.1f && dist <= 500.0f && fabs(angle) <= (FOV / 2.0f) + 0.2f) {
        visibility = get_enemy_visibility(sfml, enemy, enemy_id);
        enemy->visible = (visibility.slice_count > 0) ? 1 : enemy->visible;
    }
    if (!enemy->visible)
        return;
    enemy->distance = dist;
    calculate_sprite_scale_and_position(sfml, enemy, window_size, angle);
    update_sprite_properties(enemy);
    sfSprite_setColor(enemy->current->sprite, fetch_current_color(enemy, sfml,
        dist));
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

static float calculate_enemy_distance(enemy_t *enemy, player_t *player)
{
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;

    return sqrt(dx * dx + dy * dy);
}

static int get_visible_enemies(sfml_t *sfml,
    enemy_distance_t *enemies_by_distance)
{
    int visible_count = 0;
    float distance;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        distance = calculate_enemy_distance(sfml->game->enemies[i],
            sfml->game->player);
        if (distance < 500.0f) {
            enemies_by_distance[visible_count].enemy = sfml->game->enemies[i];
            enemies_by_distance[visible_count].index = i;
            enemies_by_distance[visible_count].distance = distance;
            visible_count++;
        }
    }
    return visible_count;
}

static void sort_enemies_by_distance(enemy_distance_t *enemies_by_distance,
    int count)
{
    int j;
    enemy_distance_t key;

    for (int i = 1; i < count; i++) {
        key = enemies_by_distance[i];
        j = i - 1;
        while (j >= 0 && enemies_by_distance[j].distance > key.distance) {
            enemies_by_distance[j + 1] = enemies_by_distance[j];
            j--;
        }
        enemies_by_distance[j + 1] = key;
    }
}

static void update_visible_enemies(sfml_t *sfml,
    enemy_distance_t *enemies_by_distance, int visible_count)
{
    for (int i = 0; i < visible_count; i++) {
        update_enemy_position(sfml, enemies_by_distance[i].enemy,
            enemies_by_distance[i].index);
        update_enemy(sfml, enemies_by_distance[i].enemy,
            enemies_by_distance[i].index);
    }
}

static void update_distant_enemies(sfml_t *sfml)
{
    float distance;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        distance = calculate_enemy_distance(sfml->game->enemies[i],
            sfml->game->player);
        if (distance >= 500.0f) {
            update_enemy_position(sfml, sfml->game->enemies[i], i);
            update_enemy(sfml, sfml->game->enemies[i], i);
        }
    }
}

void update_enemies(sfml_t *sfml)
{
    static float last_update = 0.0f;
    enemy_distance_t enemies_by_distance[NUM_ENEMIES];
    int visible_count = 0;

    last_update += sfml->clocks->deltaTime;
    if (last_update >= GAME_TIC) {
        for (int i = 0; i < NUM_ENEMIES; i++)
            perform_enemy_ia(sfml, sfml->game->enemies[i]);
    }
    visible_count = get_visible_enemies(sfml, enemies_by_distance);
    sort_enemies_by_distance(enemies_by_distance, visible_count);
    update_visible_enemies(sfml, enemies_by_distance, visible_count);
    update_distant_enemies(sfml);
    if (last_update >= GAME_TIC)
        last_update = 0.0f;
}
