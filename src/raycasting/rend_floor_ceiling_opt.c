/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** rend_floor_ceiling_opt.c
*/

#include "wolf3d.h"

sfColor get_distance_color(float brightness)
{
    unsigned int value = 255 * brightness;

    if (value > 255)
        value = 255;
    return sfColor_fromRGB(value, value, value);
}

sfVertex fetch_vect(sfml_t *sfml, vect_t *vect, float ray_dir_x, float ray_dir_y, 
    float row_distance, float row_brightness, float screen_x, float screen_y)
{
    sfVector2f tex = {
        fmodf(sfml->game->player->x / 1.5 + ray_dir_x * row_distance,
        TILE_SIZE) / TILE_SIZE * sfml->game->ceiling_texture.width,
        fmodf(sfml->game->player->y / 1.5 + ray_dir_y * row_distance,
        TILE_SIZE) / TILE_SIZE * sfml->game->ceiling_texture.height
    };

    if (tex.x < 0)
        tex.x += sfml->game->ceiling_texture.width;
    if (tex.y < 0)
        tex.y += sfml->game->ceiling_texture.height;
    return (sfVertex){.position = {screen_x, screen_y},
    .color = get_distance_color(row_brightness),
    .texCoords = {tex.x, tex.y}};
}

void draw_vertices_floor(sfVertexArray *vertices, sfml_t *sfml, vect_t *vect)
{
    sfVertex v1 = fetch_vect(sfml, vect, vect->ray_dir_x1, vect->ray_dir_y1, 
        vect->row_distance1_f, vect->row_brightness1_f, vect->screen_x1, vect->screen_y1_f);
    sfVertex v2 = fetch_vect(sfml, vect, vect->ray_dir_x2, vect->ray_dir_y2, 
        vect->row_distance1_f, vect->row_brightness1_f, vect->screen_x2, vect->screen_y1_f);
    sfVertex v3 = fetch_vect(sfml, vect, vect->ray_dir_x1, vect->ray_dir_y1, 
        vect->row_distance2_f, vect->row_brightness2_f, vect->screen_x1, vect->screen_y2_f);
    sfVertex v4 = fetch_vect(sfml, vect, vect->ray_dir_x2, vect->ray_dir_y2, 
        vect->row_distance2_f, vect->row_brightness2_f, vect->screen_x2, vect->screen_y2_f);

    sfVertexArray_append(vertices, v1);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v3);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v4);
    sfVertexArray_append(vertices, v3);
}

void draw_vertices_ceiling(sfVertexArray *vertices, sfml_t *sfml, vect_t *vect)
{
    sfVertex v1 = fetch_vect(sfml, vect, vect->ray_dir_x1, vect->ray_dir_y1, 
        vect->row_distance1_c, vect->row_brightness1_c, vect->screen_x1, vect->screen_y1_c);
    sfVertex v2 = fetch_vect(sfml, vect, vect->ray_dir_x2, vect->ray_dir_y2, 
        vect->row_distance1_c, vect->row_brightness1_c, vect->screen_x2, vect->screen_y1_c);
    sfVertex v3 = fetch_vect(sfml, vect, vect->ray_dir_x1, vect->ray_dir_y1, 
        vect->row_distance2_c, vect->row_brightness2_c, vect->screen_x1, vect->screen_y2_c);
    sfVertex v4 = fetch_vect(sfml, vect, vect->ray_dir_x2, vect->ray_dir_y2, 
        vect->row_distance2_c, vect->row_brightness2_c, vect->screen_x2, vect->screen_y2_c);

    sfVertexArray_append(vertices, v1);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v3);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v4);
    sfVertexArray_append(vertices, v3);
}

void render_floor_ceiling_optimized(sfml_t *sfml)
{
    vect_t vect;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float horizon = window_size.y / 2 + sfml->game->player->bob_offset;
    sfVertexArray *ceiling_vertices = sfVertexArray_create();
    sfVertexArray *floor_vertices = sfVertexArray_create();
    sfVertexArray_setPrimitiveType(ceiling_vertices, sfTriangles);
    sfVertexArray_setPrimitiveType(floor_vertices, sfTriangles);
    
    float distance_proj_plane = (window_size.y / 2) / tanf(FOV / 2.0f);
    float camera_x_cos = cosf(sfml->game->player->angle - FOV / 2.0f);
    float camera_x_sin = sinf(sfml->game->player->angle - FOV / 2.0f);
    float camera_y_cos = cosf(sfml->game->player->angle + FOV / 2.0f);
    float camera_y_sin = sinf(sfml->game->player->angle + FOV / 2.0f);

    for (int y = 0; y < GRID_SIZE_Y; y++) {
        float factor1 = powf((float)y / GRID_SIZE_Y, 1.5f);
        float factor2 = powf((float)(y + 1) / GRID_SIZE_Y, 1.5f);
        vect.screen_y1_f = horizon + factor1 * (window_size.y - horizon);
        vect.screen_y2_f = horizon + factor2 * (window_size.y - horizon);
        vect.row_distance1_f = PLAYER_HEIGHT * distance_proj_plane / (vect.screen_y1_f - horizon);
        vect.row_distance2_f = PLAYER_HEIGHT * distance_proj_plane / (vect.screen_y2_f - horizon);
        vect.row_brightness1_f = 1.0f / (1.0f + vect.row_distance1_f * 0.002f);
        vect.row_brightness2_f = 1.0f / (1.0f + vect.row_distance2_f * 0.002f);
        vect.screen_y1_c = factor1 * horizon;
        vect.screen_y2_c = factor2 * horizon;
        vect.row_distance1_c = PLAYER_HEIGHT * distance_proj_plane / (horizon - vect.screen_y1_c);
        vect.row_distance2_c = PLAYER_HEIGHT * distance_proj_plane / (horizon - vect.screen_y2_c);
        vect.row_brightness1_c = 1.0f / (1.0f + vect.row_distance1_c * 0.002f);
        vect.row_brightness2_c = 1.0f / (1.0f + vect.row_distance2_c * 0.002f);
        for (int x = 0; x < GRID_SIZE_X; x++) {
            vect.screen_x1 = (float)x * window_size.x / GRID_SIZE_X;
            vect.screen_x2 = (float)(x + 1) * window_size.x / GRID_SIZE_X;
            vect.ray_dir_x1 = camera_x_cos + (camera_y_cos - camera_x_cos) * ((float)x / GRID_SIZE_X);
            vect.ray_dir_y1 = camera_x_sin + (camera_y_sin - camera_x_sin) * ((float)x / GRID_SIZE_X);
            vect.ray_dir_x2 = camera_x_cos + (camera_y_cos - camera_x_cos) * ((float)(x + 1) / GRID_SIZE_X);
            vect.ray_dir_y2 = camera_x_sin + (camera_y_sin - camera_x_sin) * ((float)(x + 1) / GRID_SIZE_X);
            draw_vertices_ceiling(ceiling_vertices, sfml, &vect);
            draw_vertices_floor(floor_vertices, sfml, &vect);
        }
    }
    sfRenderStates ceiling_states = { .blendMode = sfBlendAlpha, .transform =
        sfTransform_Identity, .texture = sfml->game->ceiling_texture.texture,
        .shader = NULL };
    sfRenderWindow_drawVertexArray(sfml->window, ceiling_vertices, &ceiling_states);
    sfRenderStates floor_states = { .blendMode = sfBlendAlpha, .transform =
        sfTransform_Identity, .texture = sfml->game->floor_texture.texture,
        .shader = NULL };
    sfRenderWindow_drawVertexArray(sfml->window, floor_vertices, &floor_states);
    sfVertexArray_destroy(ceiling_vertices);
    sfVertexArray_destroy(floor_vertices);
}
