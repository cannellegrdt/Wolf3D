/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** raycasting.c
*/

#include "wolf3d.h"

static float get_horizontal_y_intercept(sfml_t *sfml, float ray_angle)
{
    float yintercept = 0;

    yintercept = sfml->game->player->y / TILE_SIZE;
    yintercept = floor(yintercept);
    yintercept *= TILE_SIZE;
    if (is_ray_facing_down(ray_angle))
        yintercept += TILE_SIZE;
    return (yintercept);
}

static float get_horizontal_x_intercept(sfml_t *sfml, float ray_angle,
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

static void get_horizontal_steps(float ray_angle, float *xstep, float *ystep)
{
    float tan_a = 0;

    tan_a = tan(ray_angle);
    *ystep = TILE_SIZE;
    if (is_ray_facing_up(ray_angle))
        *ystep = -*ystep;
    *xstep = TILE_SIZE / tan_a;
    if ((is_ray_facing_left(ray_angle) && *xstep > 0)
        || (is_ray_facing_right(ray_angle) && *xstep < 0))
        *xstep = -*xstep;
}

static float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
{
    float yintercept = 0;
    float xintercept = 0;
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;

    yintercept = get_horizontal_y_intercept(sfml, ray_angle);
    xintercept = get_horizontal_x_intercept(sfml, ray_angle, yintercept);
    get_horizontal_steps(ray_angle, &xstep, &ystep);
    next_x = xintercept;
    next_y = yintercept;
    while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
        && next_y < MAP_HEIGHT * TILE_SIZE) {
        check_x = next_x;
        check_y = next_y;
        if (is_ray_facing_up(ray_angle))
            check_y -= 1;
        if (is_wall(sfml, check_x, check_y))
            return distance_between_points(sfml->game->player->x,
                sfml->game->player->y, next_x, next_y);
        next_x += xstep;
        next_y += ystep;
    }
    return (FLT_MAX);
}

static float get_vertical_x_intercept(sfml_t *sfml, float ray_angle)
{
    float xintercept = 0;

    xintercept = sfml->game->player->x / TILE_SIZE;
    xintercept = floor(xintercept);
    xintercept *= TILE_SIZE;
    if (is_ray_facing_right(ray_angle))
        xintercept += TILE_SIZE;
    return (xintercept);
}

static float get_vertical_y_intercept(sfml_t *sfml, float ray_angle,
    float xintercept)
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

static void get_vertical_steps(float ray_angle, float *xstep, float *ystep)
{
    float tan_a = 0;

    tan_a = tan(ray_angle);
    *xstep = TILE_SIZE;
    if (is_ray_facing_left(ray_angle))
        *xstep = -*xstep;
    *ystep = TILE_SIZE * tan_a;
    if ((is_ray_facing_up(ray_angle) && *ystep > 0)
        || (is_ray_facing_down(ray_angle) && *ystep < 0))
        *ystep = -*ystep;
}

static void init_vertical_intercepts_and_steps(sfml_t *sfml, float ray_angle,
    float *xintercept, float *yintercept, float *xstep, float *ystep)
{
    *xintercept = get_vertical_x_intercept(sfml, ray_angle);
    *yintercept = get_vertical_y_intercept(sfml, ray_angle, *xintercept);
    get_vertical_steps(ray_angle, xstep, ystep);
}

static int is_within_bounds(float next_x, float next_y)
{
    return (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
        && next_y < MAP_HEIGHT * TILE_SIZE);
}

static void adjust_for_ray_direction(float ray_angle, float next_x,
    float *check_x)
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

static float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
{
    float xintercept = 0;
    float yintercept = 0;
    float xstep = 0;
    float ystep = 0;
    float next_x = 0;
    float next_y = 0;
    float check_x = 0;
    float check_y = 0;

    init_vertical_intercepts_and_steps(sfml, ray_angle, &xintercept,
        &yintercept, &xstep, &ystep);
    next_x = xintercept;
    next_y = yintercept;
    while (is_within_bounds(next_x, next_y)) {
        adjust_for_ray_direction(ray_angle, next_x, &check_x);
        check_y = next_y;
        float distance =
            check_for_wall_hit(sfml, check_x, check_y, next_x, next_y);
        if (distance >= 0)
            return (distance);
        next_x += xstep;
        next_y += ystep;
    }
    return (FLT_MAX);
}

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

// static int handle_wall_hit(sfml_t *sfml, float check_x, float check_y,
//     int ray_id)
// {
//     int map_x = 0;
//     int map_y = 0;

//     map_x = floor(check_x / TILE_SIZE);
//     map_y = floor(check_y / TILE_SIZE);
//     if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT)
//         sfml->game->rays[ray_id].wall_hit_content =
//             sfml->game->map[map_y][map_x];
//     sfml->game->rays[ray_id].was_hit_vertical = 1;
//     return (1);
// }

// static void update_ray_hit(sfml_t *sfml, float next_x, float next_y,
//     int ray_id)
// {
//     sfml->game->rays[ray_id].wall_hit_x = next_x;
//     sfml->game->rays[ray_id].wall_hit_y = next_y;
// }

// static float calculate_horizontal_distance(sfml_t *sfml, float ray_angle)
// {
//     float yintercept = floor(sfml->game->player->y / TILE_SIZE) * TILE_SIZE;

//     if (is_ray_facing_down(ray_angle))
//         yintercept += TILE_SIZE;
//     float xintercept = sfml->game->player->x + (yintercept -
// sfml->game->player->y) / tan(ray_angle);
//     float ystep = TILE_SIZE;
//     if (is_ray_facing_up(ray_angle))
//         ystep *= -1;
//     float xstep = TILE_SIZE / tan(ray_angle);
//     if ((is_ray_facing_left(ray_angle) && xstep > 0) ||
// (is_ray_facing_right(ray_angle) && xstep < 0))
//         xstep *= -1;
//     float next_horz_touch_x = xintercept;
//     float next_horz_touch_y = yintercept;
//     while (next_horz_touch_x >= 0 && next_horz_touch_x < MAP_WIDTH
// * TILE_SIZE &&
//         next_horz_touch_y >= 0 && next_horz_touch_y < MAP_HEIGHT
// * TILE_SIZE) {
//         float x_to_check = next_horz_touch_x;
//         float y_to_check = next_horz_touch_y;
//         if (is_ray_facing_up(ray_angle))
//             y_to_check -= 1;
//         if (is_wall(sfml, x_to_check, y_to_check))
//             return distance_between_points(sfml->game->player->x,
//   sfml->game->player->y, next_horz_touch_x, next_horz_touch_y);
//         next_horz_touch_x += xstep;
//         next_horz_touch_y += ystep;
//     }
//     return FLT_MAX;
// }

// static void calculate_wall_hit_from_vertical(sfml_t *sfml, float ray_angle,
//     int ray_id)
// {
//     float xintercept = 0, yintercept = 0;
//     float xstep = 0, ystep = 0;
//     float next_x = 0, next_y = 0;
//     float check_x = 0, check_y = 0;

//     init_vertical_intercepts(sfml, ray_angle, &xintercept,
//     &yintercept, &xstep,
//         &ystep);
//     next_x = xintercept;
//     next_y = yintercept;
//     while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
//         && next_y < MAP_HEIGHT * TILE_SIZE) {
//         check_x = is_ray_facing_left(ray_angle) ? next_x - 1 : next_x;
//         check_y = next_y;
//         if (is_wall(sfml, check_x, check_y)) {
//             update_ray_hit(sfml, next_x, next_y, ray_id);
//             if (handle_wall_hit(sfml, check_x, check_y, ray_id))
//                 break;
//         }
//         next_x += xstep;
//         next_y += ystep;
//     }
// }

// static void calculate_wall_hit_from_vertical(sfml_t *sfml,
//  float ray_angle, int ray_id)
// {
//     float xintercept = floor(sfml->game->player->x / TILE_SIZE) * TILE_SIZE;

//     if (is_ray_facing_right(ray_angle))
//         xintercept += TILE_SIZE;
//     float yintercept = sfml->game->player->y + (xintercept -
//      sfml->game->player->x) * tan(ray_angle);
//     float xstep = TILE_SIZE;
//     if (is_ray_facing_left(ray_angle))
//         xstep *= -1;
//     float ystep = TILE_SIZE * tan(ray_angle);
//     if ((is_ray_facing_up(ray_angle) && ystep > 0) || (is_ray_facing_down
//    (ray_angle) && ystep < 0))
//         ystep *= -1;
//     float next_vert_touch_x = xintercept;
//     float next_vert_touch_y = yintercept;
//     while (next_vert_touch_x >= 0 && next_vert_touch_x < MAP_WIDTH
//         * TILE_SIZE &&
//         next_vert_touch_y >= 0 && next_vert_touch_y < MAP_HEIGHT
//         * TILE_SIZE) {
//         float x_to_check = next_vert_touch_x;
//         float y_to_check = next_vert_touch_y;
//         if (is_ray_facing_left(ray_angle))
//             x_to_check -= 1;
//         if (is_wall(sfml, x_to_check, y_to_check)) {
//             sfml->game->rays[ray_id].wall_hit_x = next_vert_touch_x;
//             sfml->game->rays[ray_id].wall_hit_y = next_vert_touch_y;
//             int map_x = (int)floor(x_to_check / TILE_SIZE);
//             int map_y = (int)floor(y_to_check / TILE_SIZE);
//             if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0
//                 && map_y < MAP_HEIGHT) {
//                 sfml->game->rays[ray_id].wall_hit_content =
//                 sfml->game->map[map_y][map_x];
//             }
//             sfml->game->rays[ray_id].was_hit_vertical = 1;
//             break;
//         }
//         next_vert_touch_x += xstep;
//         next_vert_touch_y += ystep;
//     }
// }

// static void calculate_wall_hit_from_vertical(sfml_t *sfml, float ray_angle,
//     int ray_id)
// {
//     float xintercept = 0;
//     float yintercept = 0;
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;
//     int map_x = 0;
//     int map_y = 0;

//     xintercept = get_vertical_x_intercept(sfml, ray_angle);
//     yintercept = get_vertical_y_intercept(sfml, ray_angle, xintercept);
//     get_vertical_steps(ray_angle, &xstep, &ystep);
//     next_x = xintercept;
//     next_y = yintercept;
//     while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
//         && next_y < MAP_HEIGHT * TILE_SIZE) {
//         check_x = next_x;
//         check_y = next_y;
//         if (is_ray_facing_left(ray_angle))
//             check_x -= 1;
//         if (is_wall(sfml, check_x, check_y)) {
//             sfml->game->rays[ray_id].wall_hit_x = next_x;
//             sfml->game->rays[ray_id].wall_hit_y = next_y;
//             map_x = floor(check_x / TILE_SIZE);
//             map_y = floor(check_y / TILE_SIZE);
//             if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0
//                 && map_y < MAP_HEIGHT)
//                 sfml->game->rays[ray_id].wall_hit_content =
//                     sfml->game->map[map_y][map_x];
//             sfml->game->rays[ray_id].was_hit_vertical = 1;
//             break;
//         }
//         next_x += xstep;
//         next_y += ystep;
//     }
// }
// static void calculate_wall_hit_from_horizontal(sfml_t *sfml,
//       float ray_angle, int ray_id)
// {
//     float yintercept = floor(sfml->game->player->y / TILE_SIZE)
//      * TILE_SIZE;

//     if (is_ray_facing_down(ray_angle))
//         yintercept += TILE_SIZE;
//     float xintercept = sfml->game->player->x + (yintercept -
//       sfml->game->player->y) / tan(ray_angle);
//     float ystep = TILE_SIZE;
//     if (is_ray_facing_up(ray_angle))
//         ystep *= -1;
//     float xstep = TILE_SIZE / tan(ray_angle);
//     if ((is_ray_facing_left(ray_angle) && xstep > 0) || (is_ray_facing_right
// (ray_angle) && xstep < 0))
//         xstep *= -1;
//     float next_horz_touch_x = xintercept;
//     float next_horz_touch_y = yintercept;
//     while (next_horz_touch_x >= 0 && next_horz_touch_x < MAP_WIDTH
//       * TILE_SIZE &&
//         next_horz_touch_y >= 0 && next_horz_touch_y < MAP_HEIGHT
//          * TILE_SIZE) {
//         float x_to_check = next_horz_touch_x;
//         float y_to_check = next_horz_touch_y;
//         if (is_ray_facing_up(ray_angle))
//             y_to_check -= 1;
//         if (is_wall(sfml, x_to_check, y_to_check)) {
//             sfml->game->rays[ray_id].wall_hit_x = next_horz_touch_x;
//             sfml->game->rays[ray_id].wall_hit_y = next_horz_touch_y;
//             int map_x = (int)floor(x_to_check / TILE_SIZE);
//             int map_y = (int)floor(y_to_check / TILE_SIZE);
//             if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y
// < MAP_HEIGHT)
//                 sfml->game->rays[ray_id].wall_hit_content =
//     sfml->game->map[map_y][map_x];
//             sfml->game->rays[ray_id].was_hit_vertical = 0;
//             break;
//         }
//         next_horz_touch_x += xstep;
//         next_horz_touch_y += ystep;
//     }
// }

// static void calculate_wall_hit_from_horizontal(sfml_t *sfml,
// float ray_angle,
//     int ray_id)
// {
//     float yintercept = 0;
//     float xintercept = 0;
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;
//     int map_x = 0;
//     int map_y = 0;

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
//         if (is_wall(sfml, check_x, check_y)) {
//             sfml->game->rays[ray_id].wall_hit_x = next_x;
//             sfml->game->rays[ray_id].wall_hit_y = next_y;
//             map_x = floor(check_x / TILE_SIZE);
//             map_y = floor(check_y / TILE_SIZE);
//             if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0
//                 && map_y < MAP_HEIGHT)
//                 sfml->game->rays[ray_id].wall_hit_content =
//                     sfml->game->map[map_y][map_x];
//             sfml->game->rays[ray_id].was_hit_vertical = 0;
//             break;
//         }
//         next_x += xstep;
//         next_y += ystep;
//     }
// }

// static float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
// {
//     float xintercept = 0;
//     float yintercept = 0;
//     float xstep = 0;
//     float ystep = 0;
//     float next_x = 0;
//     float next_y = 0;
//     float check_x = 0;
//     float check_y = 0;

//     xintercept = get_vertical_x_intercept(sfml, ray_angle);
//     yintercept = get_vertical_y_intercept(sfml, ray_angle, xintercept);
//     get_vertical_steps(ray_angle, &xstep, &ystep);
//     next_x = xintercept;
//     next_y = yintercept;
//     while (next_x >= 0 && next_x < MAP_WIDTH * TILE_SIZE && next_y >= 0
//         && next_y < MAP_HEIGHT * TILE_SIZE) {
//         check_x = next_x;
//         check_y = next_y;
//         if (is_ray_facing_left(ray_angle))
//             check_x -= 1;
//         if (is_wall(sfml, check_x, check_y))
//             return distance_between_points(sfml->game->player->x,
//                 sfml->game->player->y, next_x, next_y);
//         next_x += xstep;
//         next_y += ystep;
//     }
//     return FLT_MAX;
// }

// static float calculate_vertical_distance(sfml_t *sfml, float ray_angle)
// {
//     float xintercept = floor(sfml->game->player->x / TILE_SIZE) * TILE_SIZE;

//     if (is_ray_facing_right(ray_angle))
//         xintercept += TILE_SIZE;
//     float yintercept = sfml->game->player->y + (xintercept -
//  sfml->game->player->x) * tan(ray_angle);
//     float xstep = TILE_SIZE;
//     if (is_ray_facing_left(ray_angle))
//         xstep *= -1;
//     float ystep = TILE_SIZE * tan(ray_angle);
//     if ((is_ray_facing_up(ray_angle) && ystep > 0) ||
// (is_ray_facing_down(ray_angle) && ystep < 0))
//         ystep *= -1;
//     float next_vert_touch_x = xintercept;
//     float next_vert_touch_y = yintercept;
//     while (next_vert_touch_x >= 0 && next_vert_touch_x < MAP_WIDTH
//  * TILE_SIZE &&
//         next_vert_touch_y >= 0 && next_vert_touch_y < MAP_HEIGHT
// * TILE_SIZE) {
//         float x_to_check = next_vert_touch_x;
//         float y_to_check = next_vert_touch_y;
//         if (is_ray_facing_left(ray_angle))
//             x_to_check -= 1;
//         if (is_wall(sfml, x_to_check, y_to_check))
//             return distance_between_points
// (sfml->game->player->x, sfml->game->player->y,
// next_vert_touch_x, next_vert_touch_y);
//         next_vert_touch_x += xstep;
//         next_vert_touch_y += ystep;
//     }
//     return FLT_MAX;
// }
