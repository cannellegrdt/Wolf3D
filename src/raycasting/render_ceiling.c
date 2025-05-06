/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_ceiling.c
*/

#include "wolf3d.h"

static void init_ceiling_params(triangle_params_t *params, int y,
    int horizon, float distance_proj_plane)
{
    params->row_distance = PLAYER_HEIGHT * distance_proj_plane / (horizon - y);
    params->next_row_distance = PLAYER_HEIGHT * distance_proj_plane /
    (horizon - (y + 1));
    params->brightness = 1.0f / (1.0f + params->row_distance * 0.01f);
    params->next_brightness = 1.0f /
    (1.0f + params->next_row_distance * 0.01f);
}

void render_ceiling(sfml_t *sfml)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    texture_t *ceiling_texture = &sfml->game->ceiling_texture;
    int horizon = window_size.y / 2 + sfml->game->player->bob_offset;
    float distance_proj_plane = (window_size.y / 2) / tan(FOV / 2);
    sfVertexArray *ceiling_vertices = create_vertex_array();
    sfRenderStates states;
    triangle_params_t params;

    params.vertices = ceiling_vertices;
    for (int y = 0; y < horizon; y += 1) {
        init_ceiling_params(&params, y, horizon, distance_proj_plane);
        params.y = y;
        render_row(params, window_size, sfml);
    }
    states = (sfRenderStates){ .blendMode = sfBlendAlpha, .transform =
        sfTransform_Identity, .texture = ceiling_texture->texture,
        .shader = NULL };
    sfRenderWindow_drawVertexArray(sfml->window, ceiling_vertices, &states);
    sfVertexArray_destroy(ceiling_vertices);
}
