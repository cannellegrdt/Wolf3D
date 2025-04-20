/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** raycasting.c
*/

#include "wolf3d.h"

static float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
{
    float yintercept = floor(sfml->game->player->y / TILE_SIZE) * TILE_SIZE;

    if (is_ray_facing_down(ray_angle))
        yintercept += TILE_SIZE;
    float xintercept = sfml->game->player->x + (yintercept - sfml->game->player->y) / tan(ray_angle);
    float ystep = TILE_SIZE;
    if (is_ray_facing_up(ray_angle))
        ystep *= -1;
    float xstep = TILE_SIZE / tan(ray_angle);
    if ((is_ray_facing_left(ray_angle) && xstep > 0) || (is_ray_facing_right(ray_angle) && xstep < 0))
        xstep *= -1;
    float next_horz_touch_x = xintercept;
    float next_horz_touch_y = yintercept;
    while (next_horz_touch_x >= 0 && next_horz_touch_x < MAP_WIDTH * TILE_SIZE &&
        next_horz_touch_y >= 0 && next_horz_touch_y < MAP_HEIGHT * TILE_SIZE) {
        float x_to_check = next_horz_touch_x;
        float y_to_check = next_horz_touch_y;
        if (is_ray_facing_up(ray_angle))
            y_to_check -= 1;
        if (is_wall(sfml, x_to_check, y_to_check))
            return distance_between_points(sfml->game->player->x, sfml->game->player->y, next_horz_touch_x, next_horz_touch_y);
        next_horz_touch_x += xstep;
        next_horz_touch_y += ystep;
    }
    return FLT_MAX;
}

static float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
{
    float xintercept = floor(sfml->game->player->x / TILE_SIZE) * TILE_SIZE;

    if (is_ray_facing_right(ray_angle))
        xintercept += TILE_SIZE;
    float yintercept = sfml->game->player->y + (xintercept - sfml->game->player->x) * tan(ray_angle);
    float xstep = TILE_SIZE;
    if (is_ray_facing_left(ray_angle))
        xstep *= -1;
    float ystep = TILE_SIZE * tan(ray_angle);
    if ((is_ray_facing_up(ray_angle) && ystep > 0) || (is_ray_facing_down(ray_angle) && ystep < 0))
        ystep *= -1;
    float next_vert_touch_x = xintercept;
    float next_vert_touch_y = yintercept;
    while (next_vert_touch_x >= 0 && next_vert_touch_x < MAP_WIDTH * TILE_SIZE &&
        next_vert_touch_y >= 0 && next_vert_touch_y < MAP_HEIGHT * TILE_SIZE) {
        float x_to_check = next_vert_touch_x;
        float y_to_check = next_vert_touch_y;
        if (is_ray_facing_left(ray_angle))
            x_to_check -= 1;
        if (is_wall(sfml, x_to_check, y_to_check))
            return distance_between_points(sfml->game->player->x, sfml->game->player->y, next_vert_touch_x, next_vert_touch_y);
        next_vert_touch_x += xstep;
        next_vert_touch_y += ystep;
    }
    return FLT_MAX;
}

static void calculate_wall_hit_from_horizontal(sfml_t *sfml, float ray_angle, int ray_id)
{
    float yintercept = floor(sfml->game->player->y / TILE_SIZE) * TILE_SIZE;

    if (is_ray_facing_down(ray_angle))
        yintercept += TILE_SIZE;
    float xintercept = sfml->game->player->x + (yintercept - sfml->game->player->y) / tan(ray_angle);
    float ystep = TILE_SIZE;
    if (is_ray_facing_up(ray_angle))
        ystep *= -1;
    float xstep = TILE_SIZE / tan(ray_angle);
    if ((is_ray_facing_left(ray_angle) && xstep > 0) || (is_ray_facing_right(ray_angle) && xstep < 0))
        xstep *= -1;
    float next_horz_touch_x = xintercept;
    float next_horz_touch_y = yintercept;
    while (next_horz_touch_x >= 0 && next_horz_touch_x < MAP_WIDTH * TILE_SIZE &&
        next_horz_touch_y >= 0 && next_horz_touch_y < MAP_HEIGHT * TILE_SIZE) {
        float x_to_check = next_horz_touch_x;
        float y_to_check = next_horz_touch_y;
        if (is_ray_facing_up(ray_angle))
            y_to_check -= 1;
        if (is_wall(sfml, x_to_check, y_to_check)) {
            sfml->game->rays[ray_id].wall_hit_x = next_horz_touch_x;
            sfml->game->rays[ray_id].wall_hit_y = next_horz_touch_y;
            int map_x = (int)floor(x_to_check / TILE_SIZE);
            int map_y = (int)floor(y_to_check / TILE_SIZE);
            if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT)
                sfml->game->rays[ray_id].wall_hit_content = sfml->game->map[map_y][map_x];
            sfml->game->rays[ray_id].was_hit_vertical = 0;
            break;
        }
        next_horz_touch_x += xstep;
        next_horz_touch_y += ystep;
    }
}

static void calculate_wall_hit_from_vertical(sfml_t *sfml, float ray_angle, int ray_id)
{
    float xintercept = floor(sfml->game->player->x / TILE_SIZE) * TILE_SIZE;

    if (is_ray_facing_right(ray_angle))
        xintercept += TILE_SIZE;
    float yintercept = sfml->game->player->y + (xintercept - sfml->game->player->x) * tan(ray_angle);
    float xstep = TILE_SIZE;
    if (is_ray_facing_left(ray_angle))
        xstep *= -1;
    float ystep = TILE_SIZE * tan(ray_angle);
    if ((is_ray_facing_up(ray_angle) && ystep > 0) || (is_ray_facing_down(ray_angle) && ystep < 0))
        ystep *= -1;
    float next_vert_touch_x = xintercept;
    float next_vert_touch_y = yintercept;
    while (next_vert_touch_x >= 0 && next_vert_touch_x < MAP_WIDTH * TILE_SIZE &&
        next_vert_touch_y >= 0 && next_vert_touch_y < MAP_HEIGHT * TILE_SIZE) {
        float x_to_check = next_vert_touch_x;
        float y_to_check = next_vert_touch_y;
        if (is_ray_facing_left(ray_angle))
            x_to_check -= 1;
        if (is_wall(sfml, x_to_check, y_to_check)) {
            sfml->game->rays[ray_id].wall_hit_x = next_vert_touch_x;
            sfml->game->rays[ray_id].wall_hit_y = next_vert_touch_y;
            int map_x = (int)floor(x_to_check / TILE_SIZE);
            int map_y = (int)floor(y_to_check / TILE_SIZE);
            if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT) {
                sfml->game->rays[ray_id].wall_hit_content = sfml->game->map[map_y][map_x];
            }
            sfml->game->rays[ray_id].was_hit_vertical = 1;
            break;
        }
        next_vert_touch_x += xstep;
        next_vert_touch_y += ystep;
    }
}

void calculate_wall_hit(sfml_t *sfml, float ray_angle, int ray_id)
{
    float horz_distance = calculate_horizontal_distance(sfml, ray_angle);
    float vert_distance = calculate_vertical_distance(sfml, ray_angle);

    if (vert_distance < horz_distance)
        calculate_wall_hit_from_vertical(sfml, ray_angle, ray_id);
    else
        calculate_wall_hit_from_horizontal(sfml, ray_angle, ray_id);
}

static float calculate_distance(sfml_t *sfml, float ray_angle)
{
    float horz_distance = calculate_horizontal_distance(sfml, ray_angle);
    float vert_distance = calculate_vertical_distance(sfml, ray_angle);

    return vert_distance < horz_distance ? vert_distance : horz_distance;
}

void cast_ray(sfml_t *sfml, float ray_angle, int ray_id)
{
    float distance;

    ray_angle = normalize_angle(ray_angle);
    distance = calculate_distance(sfml, ray_angle);
    sfml->game->rays[ray_id].distance = distance;
    sfml->game->rays[ray_id].angle = ray_angle;
    calculate_wall_hit(sfml, ray_angle, ray_id);
}
