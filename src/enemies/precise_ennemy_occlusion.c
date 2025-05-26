/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** precise_enemy_occlusion.c
*/

#include "wolf3d.h"

static precise_visibility_cache_t visibility_cache[NUM_ENEMIES];
static int current_visibility_frame = 0;

static enemy_position_data_t calculate_enemy_pos(player_t *player,
    enemy_t *enemy)
{
    enemy_position_data_t pos_data;

    pos_data.dx = enemy->world_x - player->x;
    pos_data.dy = enemy->world_y - player->y;
    pos_data.distance = sqrtf(pos_data.dx * pos_data.dx + pos_data.dy
        * pos_data.dy);
    pos_data.relative_angle = normalize_angle_range(atan2f(pos_data.dy,
        pos_data.dx) - player->angle);
    return pos_data;
}

static float calculate_angular_size(enemy_t *enemy, float distance)
{
    sfVector2i enemy_size = get_enemy_frame_size(enemy->type);
    return atan2f((enemy_size.x * enemy->scale) / 2.0f, distance);
}

typedef struct ray_indices_s {
    int left_ray;
    int right_ray;
    int ray_count;
} ray_indices_t;

static ray_indices_t calculate_ray_indices(float relative_angle,
    float angular_size)
{
    ray_indices_t indices;
    int temp;
    float left_angle = relative_angle - angular_size;
    float right_angle = relative_angle + angular_size;
    
    indices.left_ray = (int)((left_angle + FOV / 2.0f) * NUM_RAYS / FOV);
    indices.right_ray = (int)((right_angle + FOV / 2.0f) * NUM_RAYS / FOV);
    indices.left_ray = fmaxf(0, fminf(NUM_RAYS - 1, indices.left_ray));
    indices.right_ray = fmaxf(0, fminf(NUM_RAYS - 1, indices.right_ray));
    if (indices.left_ray > indices.right_ray) {
        temp = indices.left_ray;
        indices.left_ray = indices.right_ray;
        indices.right_ray = temp;
    }
    indices.ray_count = indices.right_ray - indices.left_ray + 1;
    return indices;
}

static float *calculate_mask(sfml_t *sfml, ray_indices_t indices,
    float enemy_distance, int *visible_count)
{
    float *visibility_mask;
    ray_t *ray;

    if (indices.ray_count <= 0) {
        *visible_count = 0;
        return NULL;
    }
    visibility_mask = salloc(indices.ray_count * sizeof(float));
    *visible_count = 0;
    for (int i = indices.left_ray; i <= indices.right_ray; i++) {
        ray = &sfml->game->rays[i];
        if (ray->distance < enemy_distance - 10.0f)
            visibility_mask[i - indices.left_ray] = 0.0f;
        else {
            visibility_mask[i - indices.left_ray] = 1.0f;
            (*visible_count)++;
        }
    }
    return visibility_mask;
}

precise_enemy_visibility_t calculate_precise_enemy_visibility(sfml_t *sfml,
    enemy_t *enemy)
{
    precise_enemy_visibility_t visibility = {0};
    enemy_position_data_t pos_data = calculate_enemy_pos(sfml->game->player,
        enemy);
    ray_indices_t ind;
    int visible_count;
    float *vis_mask;

    if (!(fabs(pos_data.relative_angle) <= FOV / 2.0f))
        return visibility;
    ind = calculate_ray_indices(pos_data.relative_angle,
        calculate_angular_size(enemy, pos_data.distance));
    if (ind.ray_count <= 0)
        return visibility;
    vis_mask = calculate_mask(sfml, ind, pos_data.distance, &visible_count);
    visibility.start_ray = ind.left_ray;
    visibility.end_ray = ind.right_ray;
    visibility.visibility_mask = vis_mask;
    visibility.visible_rays = visible_count;
    visibility.total_visibility = (float)visible_count / ind.ray_count;
    return visibility;
}

precise_enemy_visibility_t get_cached_precise_enemy_visibility(sfml_t *sfml,
    enemy_t *enemy, int enemy_id)
{
    player_t *player = sfml->game->player;
    precise_visibility_cache_t *cache = &visibility_cache[enemy_id];

    if (cache->frame_calculated == current_visibility_frame &&
        fabs(cache->last_player_x - player->x) < 5.0f &&
        fabs(cache->last_player_y - player->y) < 5.0f &&
        fabs(cache->last_player_angle - player->angle) < 0.02f &&
        fabs(cache->last_enemy_x - enemy->world_x) < 2.0f &&
        fabs(cache->last_enemy_y - enemy->world_y) < 2.0f)
        return cache->cached_visibility;
    if (cache->cached_visibility.visibility_mask)
        free(cache->cached_visibility.visibility_mask);
    cache->cached_visibility = calculate_precise_enemy_visibility(sfml, enemy);
    cache->last_player_x = player->x;
    cache->last_player_y = player->y;
    cache->last_player_angle = player->angle;
    cache->last_enemy_x = enemy->world_x;
    cache->last_enemy_y = enemy->world_y;
    cache->frame_calculated = current_visibility_frame;
    return cache->cached_visibility;
}

static sprite_properties_t save_sprite_properties(sfSprite *sprite)
{
    sprite_properties_t props;

    props.original_rect = sfSprite_getTextureRect(sprite);
    props.original_pos = sfSprite_getPosition(sprite);
    props.scale = sfSprite_getScale(sprite);
    return props;
}

static void draw_enemy_with_partial_occlusion(sfml_t *sfml, sfSprite *sprite,
    precise_enemy_visibility_t visibility, sprite_properties_t props)
{
    int ray_count = visibility.end_ray - visibility.start_ray + 1;
    float segment_width = (float)props.original_rect.width / ray_count;
    sfIntRect segment_rect;
    sfVector2f segment_pos;

    for (int i = 0; i < ray_count; i++) {
        if (visibility.visibility_mask[i] > 0.5f) {
            segment_rect.left = props.original_rect.left + (int)(i *
                segment_width);
            segment_rect.top = props.original_rect.top;
            segment_rect.width = (int)segment_width + 1;
            segment_rect.height = props.original_rect.height;
            segment_pos.x = props.original_pos.x + (i * segment_width *
                props.scale.x);
            segment_pos.y = props.original_pos.y;
            sfSprite_setTextureRect(sprite, segment_rect);
            sfSprite_setPosition(sprite, segment_pos);
            sfRenderWindow_drawSprite(sfml->window, sprite, NULL);
        }
    }
}

void draw_enemy_with_precise_occlusion(sfml_t *sfml, enemy_t *enemy,
    int enemy_id)
{
    precise_enemy_visibility_t visibility =
        get_cached_precise_enemy_visibility(sfml, enemy, enemy_id);
    sfSprite *sprite = enemy->current->sprite;
    sprite_properties_t props;

    if (!(visibility.total_visibility > 0.01f))
        return;
    props = save_sprite_properties(sprite);
    if (visibility.total_visibility >= 0.99f) {
        sfRenderWindow_drawSprite(sfml->window, sprite, NULL);
        return;
    }
    draw_enemy_with_partial_occlusion(sfml, sprite, visibility, props);
    sfSprite_setTextureRect(sprite, props.original_rect);
    sfSprite_setPosition(sprite, props.original_pos);
}

static int collect_visible_enemies(sfml_t *sfml,
    enemy_depth_t *visible_enemies)
{
    int visible_count = 0;
    precise_enemy_visibility_t visibility;

    current_visibility_frame++;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (!sfml->game->enemies[i]->visible)
            continue;
        visibility = get_cached_precise_enemy_visibility(sfml,
            sfml->game->enemies[i], i);
        if (visibility.total_visibility > 0.01f) {
            visible_enemies[visible_count].enemy = sfml->game->enemies[i];
            visible_enemies[visible_count].distance =
                sfml->game->enemies[i]->distance;
            visible_count++;
        }
    }
    return visible_count;
}

static void sort_enemies_by_distance(enemy_depth_t *visible_enemies,
    int visible_count, int i)
{
    enemy_depth_t temp;

    for (int j = 0; j < visible_count - i - 1; j++) {
        if (visible_enemies[j].distance < visible_enemies[j + 1].distance) {
            temp = visible_enemies[j];
            visible_enemies[j] = visible_enemies[j + 1];
            visible_enemies[j + 1] = temp;
        }
    }
}

static int find_enemy_id(sfml_t *sfml, enemy_t *target_enemy)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (sfml->game->enemies[i] == target_enemy)
            return i;
    }
    return -1;
}

static void draw_visible_enemies(sfml_t *sfml, enemy_depth_t *visible_enemies,
    int visible_count)
{
    int enemy_id = -1;

    for (int i = 0; i < visible_count; i++) {
        enemy_id = find_enemy_id(sfml, visible_enemies[i].enemy);
        if (enemy_id != -1)
            draw_enemy_with_precise_occlusion(sfml, visible_enemies[i].enemy,
                enemy_id);
    }
}

void draw_enemies_with_precise_occlusion(sfml_t *sfml)
{
    enemy_depth_t visible_enemies[NUM_ENEMIES];
    int visible_count = collect_visible_enemies(sfml, visible_enemies);

    for (int i = 0; i < visible_count - 1; i++)
        sort_enemies_by_distance(visible_enemies, visible_count, i);
    draw_visible_enemies(sfml, visible_enemies, visible_count);
}

void cleanup_precise_visibility_cache(void)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (visibility_cache[i].cached_visibility.visibility_mask) {
            free(visibility_cache[i].cached_visibility.visibility_mask);
            visibility_cache[i].cached_visibility.visibility_mask = NULL;
        }
    }
}
