/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render.c
*/

#include "wolf3d.h"

void render_ceiling(sfml_t *sfml)
{
    sfRectangleShape* ceiling = sfRectangleShape_create();

    sfRectangleShape_setSize(ceiling,
        (sfVector2f){WINDOW_WIDTH, WINDOW_HEIGHT / 2});
    sfRectangleShape_setPosition(ceiling,
        (sfVector2f){0, 0});
    sfRectangleShape_setFillColor(ceiling,
        sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(sfml->window, ceiling, NULL);
    sfRectangleShape_destroy(ceiling);
}

void render_floor(sfml_t *sfml)
{
    sfRectangleShape* floor = sfRectangleShape_create();

    sfRectangleShape_setSize(floor,
        (sfVector2f){WINDOW_WIDTH, WINDOW_HEIGHT / 2});
    sfRectangleShape_setPosition(floor,
        (sfVector2f){0, WINDOW_HEIGHT / 2});
    sfRectangleShape_setFillColor(floor,
        sfColor_fromRGB(60, 40, 30));
    sfRenderWindow_drawRectangleShape(sfml->window, floor, NULL);
    sfRectangleShape_destroy(floor);
}

void render_wall_columns(sfml_t *sfml)
{
    float strip_width = (float)WINDOW_WIDTH / NUM_RAYS;
    float perpendicular_distance;
    float distance_proj_plane;
    float projected_wall_height;
    float wall_strip_height;
    float wall_top_pixel;
    sfRectangleShape* wall_strip;
    sfColor color;

    for (int i = 0; i < NUM_RAYS; i++) {
        if (sfml->game->rays[i].distance == FLT_MAX)
            continue;
        perpendicular_distance = sfml->game->rays[i].distance *
            cos(sfml->game->rays[i].angle - sfml->game->player->angle);
        distance_proj_plane = (WINDOW_WIDTH / 2) / tan(FOV / 2);
        projected_wall_height = (TILE_SIZE / perpendicular_distance) * distance_proj_plane;
        wall_strip_height = projected_wall_height;
        wall_top_pixel = (WINDOW_HEIGHT / 2) - (wall_strip_height / 2);
        wall_strip = sfRectangleShape_create();
        sfRectangleShape_setSize(wall_strip, (sfVector2f){strip_width + 1, wall_strip_height});
        sfRectangleShape_setPosition(wall_strip, (sfVector2f){i * strip_width, wall_top_pixel});
        if (sfml->game->rays[i].wall_hit_content == 1) {
            if (sfml->game->rays[i].was_hit_vertical)
                color = sfColor_fromRGB(180, 0, 0);
            else
                color = sfColor_fromRGB(200, 0, 0);
        } else
            color = sfColor_fromRGB(150, 150, 150);
        sfRectangleShape_setFillColor(wall_strip, color);
        sfRenderWindow_drawRectangleShape(sfml->window, wall_strip, NULL);
        sfRectangleShape_destroy(wall_strip);
    }
}

void render_walls(sfml_t *sfml)
{
    render_ceiling(sfml);
    render_floor(sfml);
    render_wall_columns(sfml);
}
