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

sfVector2f calculate_texture_coords(float ray_angle, float distance,
    player_t *player, int tex_width, int tex_height)
{
    float distance_factor = 1.05f;
    float world_x = player->x + cosf(ray_angle) * distance * distance_factor;
    float world_y = player->y + sinf(ray_angle) * distance * distance_factor;
    float tex_x = fmodf(world_x, TILE_SIZE) / TILE_SIZE * tex_width;
    float tex_y = fmodf(world_y, TILE_SIZE) / TILE_SIZE * tex_height;

    if (tex_x < 0)
        tex_x += tex_width;
    if (tex_y < 0)
        tex_y += tex_height;
    return (sfVector2f){tex_x, tex_y};
}

sfColor get_color(float brightness)
{
    return sfColor_fromRGB(255 * brightness, 255 * brightness,
        255 * brightness);
}

sfVector2f stabilize_texture_coords(sfVector2f coords, int tex_width,
    int tex_height)
{
    coords.x = roundf(coords.x);
    coords.y = roundf(coords.y);
    coords.x = fmodf(coords.x, tex_width);
    coords.y = fmodf(coords.y, tex_height);
    if (coords.x < 0)
        coords.x += tex_width;
    if (coords.y < 0)
        coords.y += tex_height;
    return coords;
}

sfVertex fetch_vect(sfml_t *sfml, float ray_dir_x, float ray_dir_y, float row_distance,
    float row_brightness, float screen_x, float screen_y)
{
    sfVector2f tex = {
        fmodf(sfml->game->player->x + ray_dir_x * row_distance, TILE_SIZE) /
        TILE_SIZE * sfml->game->ceiling_texture.width,
        fmodf(sfml->game->player->y + ray_dir_y * row_distance, TILE_SIZE) /
        TILE_SIZE * sfml->game->ceiling_texture.height
    };

    if (tex.x < 0)
        tex.x += sfml->game->ceiling_texture.width;
    if (tex.y < 0)
        tex.y += sfml->game->ceiling_texture.height;
    return (sfVertex){.position = {screen_x, screen_y},
    .color = get_distance_color(row_brightness),
    .texCoords = {tex.x, tex.y}};
}

void render_floor_ceiling_optimized(sfml_t *sfml)
{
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
    
        float screen_y1_f = horizon + factor1 * (window_size.y - horizon);
        float screen_y2_f = horizon + factor2 * (window_size.y - horizon);
        float row_distance1_f = PLAYER_HEIGHT * distance_proj_plane / (screen_y1_f - horizon);
        float row_distance2_f = PLAYER_HEIGHT * distance_proj_plane / (screen_y2_f - horizon);
        float row_brightness1_f = 1.0f / (1.0f + row_distance1_f * 0.002f);
        float row_brightness2_f = 1.0f / (1.0f + row_distance2_f * 0.002f);

        float screen_y1_c = factor1 * horizon;
        float screen_y2_c = factor2 * horizon;
        float row_distance1_c = PLAYER_HEIGHT * distance_proj_plane / (horizon - screen_y1_c);
        float row_distance2_c = PLAYER_HEIGHT * distance_proj_plane / (horizon - screen_y2_c);
        float row_brightness1_c = 1.0f / (1.0f + row_distance1_c * 0.002f);
        float row_brightness2_c = 1.0f / (1.0f + row_distance2_c * 0.002f);

        for (int x = 0; x < GRID_SIZE_X; x++) {
            float screen_x1 = (float)x * window_size.x / GRID_SIZE_X;
            float screen_x2 = (float)(x + 1) * window_size.x / GRID_SIZE_X;
            
            float ray_dir_x1 = camera_x_cos + (camera_y_cos - camera_x_cos) * ((float)x / GRID_SIZE_X);
            float ray_dir_y1 = camera_x_sin + (camera_y_sin - camera_x_sin) * ((float)x / GRID_SIZE_X);
            float ray_dir_x2 = camera_x_cos + (camera_y_cos - camera_x_cos) * ((float)(x + 1) / GRID_SIZE_X);
            float ray_dir_y2 = camera_x_sin + (camera_y_sin - camera_x_sin) * ((float)(x + 1) / GRID_SIZE_X);

            sfVertex v1c = fetch_vect(sfml, ray_dir_x1, ray_dir_y1, row_distance1_c, row_brightness1_c, screen_x1, screen_y1_c);
            sfVertex v2c = fetch_vect(sfml, ray_dir_x2, ray_dir_y2, row_distance1_c, row_brightness1_c, screen_x2, screen_y1_c);
            sfVertex v3c = fetch_vect(sfml, ray_dir_x1, ray_dir_y1, row_distance2_c, row_brightness2_c, screen_x1, screen_y2_c);
            sfVertex v4c = fetch_vect(sfml, ray_dir_x2, ray_dir_y2, row_distance2_c, row_brightness2_c, screen_x2, screen_y2_c);
            sfVertexArray_append(ceiling_vertices, v1c);
            sfVertexArray_append(ceiling_vertices, v2c);
            sfVertexArray_append(ceiling_vertices, v3c);
            sfVertexArray_append(ceiling_vertices, v2c);
            sfVertexArray_append(ceiling_vertices, v4c);
            sfVertexArray_append(ceiling_vertices, v3c);
    
            sfVertex v1f = fetch_vect(sfml, ray_dir_x1, ray_dir_y1, row_distance1_f, row_brightness1_f, screen_x1, screen_y1_f);
            sfVertex v2f = fetch_vect(sfml, ray_dir_x2, ray_dir_y2, row_distance1_f, row_brightness1_f, screen_x2, screen_y1_f);
            sfVertex v3f = fetch_vect(sfml, ray_dir_x1, ray_dir_y1, row_distance2_f, row_brightness2_f, screen_x1, screen_y2_f);
            sfVertex v4f = fetch_vect(sfml, ray_dir_x2, ray_dir_y2, row_distance2_f, row_brightness2_f, screen_x2, screen_y2_f);
            sfVertexArray_append(floor_vertices, v1f);
            sfVertexArray_append(floor_vertices, v2f);
            sfVertexArray_append(floor_vertices, v3f);
            sfVertexArray_append(floor_vertices, v2f);
            sfVertexArray_append(floor_vertices, v4f);
            sfVertexArray_append(floor_vertices, v3f);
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