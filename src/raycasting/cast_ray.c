/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** raycasting.c
*/

#include "wolf3d.h"

static void init_horizontal_intercepts(sfml_t *sfml, float ray_angle,
    float *xintercept, float *yintercept, float *xstep, float *ystep)
{
    *yintercept = get_horizontal_y_intercept(sfml, ray_angle);
    *xintercept = get_horizontal_x_intercept(sfml, ray_angle, *yintercept);
    get_horizontal_steps(ray_angle, xstep, ystep);
}

static void init_next_coordinates(float xintercept, float yintercept,
    float *next_x, float *next_y)
{
    *next_x = xintercept;
    *next_y = yintercept;
}

static int check_wall_hit(sfml_t *sfml, float check_x, float check_y,
    int ray_id, float next_x, float next_y)
{
    int map_x = 0;
    int map_y = 0;

    if (is_wall(sfml, check_x, check_y)) {
        sfml->game->rays[ray_id].wall_hit_x = next_x;
        sfml->game->rays[ray_id].wall_hit_y = next_y;
        map_x = floor(check_x / TILE_SIZE);
        map_y = floor(check_y / TILE_SIZE);
        if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0
            && map_y < MAP_HEIGHT)
            sfml->game->rays[ray_id].wall_hit_content =
                sfml->game->map[map_y][map_x];
        sfml->game->rays[ray_id].was_hit_vertical = 0;
        return (1);
    }
    return (0);
}

static void calculate_wall_hit_from_horizontal(sfml_t *sfml, float ray_angle,
    int ray_id)
{
    float xintercept = 0;
    float yintercept = 0;
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;

    init_horizontal_intercepts(sfml, ray_angle, &xintercept, &yintercept,
        &xstep, &ystep);
    init_next_coordinates(xintercept, yintercept, &next_x, &next_y);
    while (is_within_bounds(next_x, next_y)) {
        adjust_for_ray_direction(ray_angle, next_y, &check_y);
        check_x = next_x;
        if (check_wall_hit(sfml, check_x, check_y, ray_id, next_x, next_y))
            break;
        next_x += xstep;
        next_y += ystep;
    }
}

static void init_vertical_intercepts(sfml_t *sfml, float ray_angle,
    float *xintercept, float *yintercept, float *xstep, float *ystep)
{
    *xintercept = get_vertical_x_intercept(sfml, ray_angle);
    *yintercept = get_vertical_y_intercept(sfml, ray_angle, *xintercept);
    get_vertical_steps(ray_angle, xstep, ystep);
}

static void calculate_wall_hit_from_vertical(sfml_t *sfml, float ray_angle,
    int ray_id)
{
    float xintercept = 0;
    float yintercept = 0;
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;

    init_vertical_intercepts(sfml, ray_angle, &xintercept, &yintercept, &xstep,
        &ystep);
    init_next_coordinates(xintercept, yintercept, &next_x, &next_y);
    while (is_within_bounds(next_x, next_y)) {
        adjust_for_ray_direction(ray_angle, next_x, &check_x);
        check_y = next_y;
        if (check_wall_hit(sfml, check_x, check_y, ray_id, next_x, next_y))
            break;
        next_x += xstep;
        next_y += ystep;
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

    return (vert_distance < horz_distance ? vert_distance : horz_distance);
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
