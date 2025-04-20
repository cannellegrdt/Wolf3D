/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** horizontal.c
*/

#include "wolf3d.h"

float get_horizontal_y_intercept(sfml_t *sfml, float ray_angle)
{
    float yintercept = 0;

    yintercept = sfml->game->player->y / TILE_SIZE;
    yintercept = floor(yintercept);
    yintercept *= TILE_SIZE;
    if (is_ray_facing_down(ray_angle))
        yintercept += TILE_SIZE;
    return (yintercept);
}

float get_horizontal_x_intercept(sfml_t *sfml, float ray_angle,
    float yintercept)
{
    float xintercept = 0;
    float ydist = 0;
    float tan_a = 0;

    ydist = yintercept - sfml->game->player->y;
    tan_a = tan(ray_angle);
    xintercept = ydist / tan_a;
    xintercept += sfml->game->player->x;
    return (xintercept);
}

void get_horizontal_steps(float ray_angle, float *xstep, float *ystep)
{
    float tan_a = 0;

    tan_a = tan(ray_angle);
    *ystep = TILE_SIZE;
    if (is_ray_facing_up(ray_angle))
        *ystep = - *ystep;
    *xstep = TILE_SIZE / tan_a;
    if ((is_ray_facing_left(ray_angle) && *xstep > 0)
        || (is_ray_facing_right(ray_angle) && *xstep < 0))
        *xstep = - *xstep;
}

void setup_horizontal_ray(sfml_t *sfml, float ray_angle, ray_data_t *ray)
{
    ray->yintercept = get_horizontal_y_intercept(sfml, ray_angle);
    ray->xintercept =
        get_horizontal_x_intercept(sfml, ray_angle, ray->yintercept);
    get_horizontal_steps(ray_angle, &ray->xstep, &ray->ystep);
    ray->next_x = ray->xintercept;
    ray->next_y = ray->yintercept;
}

float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
{
    ray_data_t ray;
    float check_x;
    float check_y;

    setup_horizontal_ray(sfml, ray_angle, &ray);
    while (ray.next_x >= 0 && ray.next_x < MAP_WIDTH * TILE_SIZE
        && ray.next_y >= 0 && ray.next_y < MAP_HEIGHT * TILE_SIZE) {
        check_x = ray.next_x;
        check_y = ray.next_y;
        if (is_ray_facing_up(ray_angle))
            check_y -= 1;
        if (is_wall(sfml, check_x, check_y))
            return distance_between_points(sfml->game->player->x,
                sfml->game->player->y, ray.next_x, ray.next_y);
        ray.next_x += ray.xstep;
        ray.next_y += ray.ystep;
    }
    return FLT_MAX;
}

// float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
// {
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;

//     setup_horizontal_ray(sfml, ray_angle, &next_x, &next_y, &xstep, &ystep);
//     while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
//         && next_y < MAP_HEIGHT * TILE_SIZE) {
//         check_x = next_x;
//         check_y = next_y;
//         if (is_ray_facing_up(ray_angle))
//             check_y -= 1;
//         if (is_wall(sfml, check_x, check_y))
//             return distance_between_points(sfml->game->player->x,
//                 sfml->game->player->y, next_x, next_y);
//         next_x += xstep;
//         next_y += ystep;
//     }
//     return (FLT_MAX);
// }

// float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
// {
//     float yintercept = 0;
//     float xintercept = 0;
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;

//     yintercept = get_horizontal_y_intercept(sfml, ray_angle);
//     xintercept = get_horizontal_x_intercept(sfml, ray_angle, yintercept);
//     get_horizontal_steps(ray_angle, &xstep, &ystep);
//     next_x = xintercept;
//     next_y = yintercept;
//     while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
//         && next_y < MAP_HEIGHT * TILE_SIZE) {
//         check_x = next_x;
//         check_y = next_y;
//         if (is_ray_facing_up(ray_angle))
//             check_y -= 1;
//         if (is_wall(sfml, check_x, check_y))
//             return distance_between_points(sfml->game->player->x,
//                 sfml->game->player->y, next_x, next_y);
//         next_x += xstep;
//         next_y += ystep;
//     }
//     return (FLT_MAX);
// }
