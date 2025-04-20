/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** vertical.c
*/

#include "wolf3d.h"

static void init_vertical_intercepts_and_steps(sfml_t *sfml, float ray_angle,
    float *xintercept, float *yintercept, float *xstep, float *ystep)
{
    *xintercept = get_vertical_x_intercept(sfml, ray_angle);
    *yintercept = get_vertical_y_intercept(sfml, ray_angle, *xintercept);
    get_vertical_steps(ray_angle, xstep, ystep);
}

int is_within_bounds(float next_x, float next_y)
{
    return (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
        && next_y < MAP_HEIGHT * TILE_SIZE);
}

void adjust_for_ray_direction(float ray_angle, float next_x, float *check_x)
{
    *check_x = is_ray_facing_left(ray_angle) ? next_x - 1 : next_x;
}

static float check_for_wall_hit(sfml_t *sfml, float check_x, float check_y,
    float next_x, float next_y)
{
    if (is_wall(sfml, check_x, check_y))
        return (distance_between_points(sfml->game->player->x,
            sfml->game->player->y, next_x, next_y));
    return (-1);
}

float get_vertical_x_intercept(sfml_t *sfml, float ray_angle)
{
    float xintercept = 0;

    xintercept = sfml->game->player->x / TILE_SIZE;
    xintercept = floor(xintercept);
    xintercept *= TILE_SIZE;
    if (is_ray_facing_right(ray_angle))
        xintercept += TILE_SIZE;
    return (xintercept);
}

float get_vertical_y_intercept(sfml_t *sfml, float ray_angle, float xintercept)
{
    float yintercept = 0;
    float xdist = 0;
    float tan_a = 0;

    xdist = xintercept - sfml->game->player->x;
    tan_a = tan(ray_angle);
    yintercept = xdist * tan_a;
    yintercept += sfml->game->player->y;
    return (yintercept);
}

void get_vertical_steps(float ray_angle, float *xstep, float *ystep)
{
    float tan_a = 0;

    tan_a = tan(ray_angle);
    *xstep = TILE_SIZE;
    if (is_ray_facing_left(ray_angle))
        *xstep = - *xstep;
    *ystep = TILE_SIZE * tan_a;
    if ((is_ray_facing_up(ray_angle) && *ystep > 0)
    || (is_ray_facing_down(ray_angle)
    && *ystep < 0)) *ystep = - *ystep;
}

float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
{
    float xintercept = 0;
    float yintercept = 0;
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;
    float distance;

    init_vertical_intercepts_and_steps(sfml, ray_angle, &xintercept,
        &yintercept, &xstep, &ystep);
    next_x = xintercept;
    next_y = yintercept;
    while (is_within_bounds(next_x, next_y)) {
        adjust_for_ray_direction(ray_angle, next_x, &check_x);
        check_y = next_y;
        distance = check_for_wall_hit(sfml, check_x, check_y, next_x, next_y);
        if (distance >= 0)
            return (distance);
        next_x += xstep;
        next_y += ystep;
    }
    return (FLT_MAX);
}
