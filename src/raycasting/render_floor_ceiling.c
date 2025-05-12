/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_floor_ceiling.c
*/

#include "wolf3d.h"

static void destroy_vertex_arrays(sfVertexArray *ceiling_vertices,
    sfVertexArray *floor_vertices)
{
    sfVertexArray_destroy(ceiling_vertices);
    sfVertexArray_destroy(floor_vertices);
}

void draw_vertices_floor(sfVertexArray *vertices, sfml_t *sfml, vect_t *vec)
{
    sfVertex v1 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x1,
        vec->ray_dir_y1, vec->row_distance1_f, vec->row_brightness1_f,
        vec->screen_x1, vec->screen_y1_f});
    sfVertex v2 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x2,
        vec->ray_dir_y2, vec->row_distance1_f, vec->row_brightness1_f,
        vec->screen_x2, vec->screen_y1_f});
    sfVertex v3 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x1,
        vec->ray_dir_y1, vec->row_distance2_f, vec->row_brightness2_f,
        vec->screen_x1, vec->screen_y2_f});
    sfVertex v4 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x2,
        vec->ray_dir_y2, vec->row_distance2_f, vec->row_brightness2_f,
        vec->screen_x2, vec->screen_y2_f});

    sfVertexArray_append(vertices, v1);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v3);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v4);
    sfVertexArray_append(vertices, v3);
}

void draw_vertices_ceiling(sfVertexArray *vertices, sfml_t *sfml, vect_t *vec)
{
    sfVertex v1 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x1,
        vec->ray_dir_y1, vec->row_distance1_c, vec->row_brightness1_c,
        vec->screen_x1, vec->screen_y1_c});
    sfVertex v2 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x2,
        vec->ray_dir_y2, vec->row_distance1_c, vec->row_brightness1_c,
        vec->screen_x2, vec->screen_y1_c});
    sfVertex v3 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x1,
        vec->ray_dir_y1, vec->row_distance2_c, vec->row_brightness2_c,
        vec->screen_x1, vec->screen_y2_c});
    sfVertex v4 = fetch_vect(sfml, (fetch_vect_params_t){vec->ray_dir_x2,
        vec->ray_dir_y2, vec->row_distance2_c, vec->row_brightness2_c,
        vec->screen_x2, vec->screen_y2_c});

    sfVertexArray_append(vertices, v1);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v3);
    sfVertexArray_append(vertices, v2);
    sfVertexArray_append(vertices, v4);
    sfVertexArray_append(vertices, v3);
}

static void setup_vertex_arrays(sfVertexArray **ceiling, sfVertexArray **floor)
{
    *ceiling = sfVertexArray_create();
    *floor = sfVertexArray_create();
    sfVertexArray_setPrimitiveType(*ceiling, sfTriangles);
    sfVertexArray_setPrimitiveType(*floor, sfTriangles);
}

static void calculate_camera_vectors(sfml_t *sfml, sfVector2f *cos,
    sfVector2f *sin)
{
    cos->x = cosf(sfml->game->player->angle - FOV / 2.0f);
    sin->x = sinf(sfml->game->player->angle - FOV / 2.0f);
    cos->y = cosf(sfml->game->player->angle + FOV / 2.0f);
    sin->y = sinf(sfml->game->player->angle + FOV / 2.0f);
}

static void calculate_row_properties(float y, float horizon,
    float window_height, vect_t *vect)
{
    float factor1 = powf(y / GRID_SIZE_Y, 1.5f);
    float factor2 = powf((y + 1) / GRID_SIZE_Y, 1.5f);

    vect->screen_y1_f = horizon + factor1 * (window_height - horizon);
    vect->screen_y2_f = horizon + factor2 * (window_height - horizon);
    vect->row_distance1_f = PLAYER_HEIGHT * (window_height / 2) /
        tanf(FOV / 2.0f) / (vect->screen_y1_f - horizon);
    vect->row_distance2_f = PLAYER_HEIGHT * (window_height / 2) /
        tanf(FOV / 2.0f) / (vect->screen_y2_f - horizon);
    vect->row_brightness1_f = 1.0f / (1.0f + vect->row_distance1_f * 0.002f);
    vect->row_brightness2_f = 1.0f / (1.0f + vect->row_distance2_f * 0.002f);
    vect->screen_y1_c = factor1 * horizon;
    vect->screen_y2_c = factor2 * horizon;
    vect->row_distance1_c = PLAYER_HEIGHT * (window_height / 2) /
        tanf(FOV / 2.0f) / (horizon - vect->screen_y1_c);
    vect->row_distance2_c = PLAYER_HEIGHT * (window_height / 2) /
        tanf(FOV / 2.0f) / (horizon - vect->screen_y2_c);
    vect->row_brightness1_c = 1.0f / (1.0f + vect->row_distance1_c * 0.002f);
    vect->row_brightness2_c = 1.0f / (1.0f + vect->row_distance2_c * 0.002f);
}

static void process_grid_cell(int x, sfml_t *sfml, vect_t *vect,
    cos_sin_t cos_sin)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);

    vect->screen_x1 = (float)x * window_size.x / GRID_SIZE_X;
    vect->screen_x2 = (float)(x + 1) * window_size.x / GRID_SIZE_X;
    vect->ray_dir_x1 = cos_sin.cos.x + (cos_sin.cos.y - cos_sin.cos.x) *
        ((float)x / GRID_SIZE_X);
    vect->ray_dir_y1 = cos_sin.sin.x + (cos_sin.sin.y - cos_sin.sin.x) *
        ((float)x / GRID_SIZE_X);
    vect->ray_dir_x2 = cos_sin.cos.x + (cos_sin.cos.y - cos_sin.cos.x) *
        ((float)(x + 1) / GRID_SIZE_X);
    vect->ray_dir_y2 = cos_sin.sin.x + (cos_sin.sin.y - cos_sin.sin.x) *
        ((float)(x + 1) / GRID_SIZE_X);
}

void render_vertex_arrays(sfml_t *sfml, sfVertexArray *ceiling,
    sfVertexArray *floor)
{
    sfRenderStates ceiling_states = { .blendMode = sfBlendAlpha,
        .transform = sfTransform_Identity,
        .texture = sfml->game->ceiling_texture.texture,
        .shader = NULL};
    sfRenderStates floor_states = { .blendMode = sfBlendAlpha,
        .transform = sfTransform_Identity,
        .texture = sfml->game->floor_texture.texture,
        .shader = NULL};

    sfRenderWindow_drawVertexArray(sfml->window, ceiling, &ceiling_states);
    sfRenderWindow_drawVertexArray(sfml->window, floor, &floor_states);
}

void render_floor_ceiling(sfml_t *sfml)
{
    sfVertexArray *ceiling_vertices;
    sfVertexArray *floor_vertices;
    vect_t vect;
    sfVector2f cos;
    sfVector2f sin;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float horizon = window_size.y / 2 + sfml->game->player->bob_offset;

    setup_vertex_arrays(&ceiling_vertices, &floor_vertices);
    calculate_camera_vectors(sfml, &cos, &sin);
    for (int y = 0; y < GRID_SIZE_Y; y++) {
        calculate_row_properties(y, horizon, window_size.y, &vect);
        for (int x = 0; x < GRID_SIZE_X; x++) {
            process_grid_cell(x, sfml, &vect, (cos_sin_t){cos, sin});
            draw_vertices_ceiling(ceiling_vertices, sfml, &vect);
            draw_vertices_floor(floor_vertices, sfml, &vect);
        }
    }
    render_vertex_arrays(sfml, ceiling_vertices, floor_vertices);
    destroy_vertex_arrays(ceiling_vertices, floor_vertices);
}
