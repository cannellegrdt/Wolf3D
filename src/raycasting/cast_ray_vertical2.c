/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** cast_ray_vertical2.c
*/

#include "wolf3d.h"

static void init_vertical_intercepts_and_steps(sfml_t *sfml, float ray_angle,
    float *xintercept, float *yintercept, float *xstep, float *ystep)
{
    *xintercept = get_vertical_x_intercept(sfml, ray_angle);
    *yintercept = get_vertical_y_intercept(sfml, ray_angle, *xintercept);
    get_vertical_steps(ray_angle, xstep, ystep);
}

static float check_for_wall_hit(sfml_t *sfml, float check_x, float check_y,
    float next_x, float next_y)
{
    if (is_wall(sfml, check_x, check_y))
        return (distance_between_points(sfml->game->player->x,
            sfml->game->player->y, next_x, next_y));
    return (-1);
}

void setup_vertical_ray(sfml_t *sfml, float ray_angle, float *next_x,
    float *next_y, float *xstep, float *ystep)
{
    float xintercept;
    float yintercept;

    init_vertical_intercepts_and_steps(sfml, ray_angle, &xintercept,
        &yintercept, xstep, ystep);
    *next_x = xintercept;
    *next_y = yintercept;
}

float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
{
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;
    float distance;

    setup_vertical_ray(sfml, ray_angle, &next_x, &next_y, &xstep, &ystep);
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

// float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
// {
//     float xintercept = 0;
//     float yintercept = 0;
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;
//     float distance;

//     init_vertical_intercepts_and_steps(sfml, ray_angle, &xintercept,
//         &yintercept, &xstep, &ystep);
//     next_x = xintercept;
//     next_y = yintercept;
//     while (is_within_bounds(next_x, next_y)) {
//         adjust_for_ray_direction(ray_angle, next_x, &check_x);
//         check_y = next_y;
//         distance = check_for_wall_hit(sfml, check_x, check_y,
//         next_x, next_y);
//         if (distance >= 0)
//             return (distance);
//         next_x += xstep;
//         next_y += ystep;
//     }
//     return (FLT_MAX);
// }
