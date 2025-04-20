/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** vertical.c
*/

#include "wolf3d.h"

int is_within_bounds(float next_x, float next_y)
{
    return (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
        && next_y < MAP_HEIGHT * TILE_SIZE);
}

void adjust_for_ray_direction(float ray_angle, float next_x, float *check_x)
{
    *check_x = is_ray_facing_left(ray_angle) ? next_x - 1 : next_x;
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
    float step = 0;

    tan_a = tan(ray_angle);
    step = TILE_SIZE;
    if (is_ray_facing_left(ray_angle))
        step = -TILE_SIZE;
    *xstep = step;
    step = TILE_SIZE * tan_a;
    if (is_ray_facing_up(ray_angle) && step > 0)
        step = -step;
    if (is_ray_facing_down(ray_angle) && step < 0)
        step = -step;
    *ystep = step;
}
