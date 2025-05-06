/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_floor.c
*/

#include "wolf3d.h"

static void init_floor_params(triangle_params_t *params, unsigned int y,
    int horizon, float distance_proj_plane)
{
    params->row_distance = PLAYER_HEIGHT * distance_proj_plane / (y - horizon);
    params->next_row_distance = PLAYER_HEIGHT * distance_proj_plane /
        ((y + 1) - horizon);
    params->brightness = 1.0f / (1.0f + params->row_distance * 0.01f);
    params->next_brightness = 1.0f / (1.0f + params->next_row_distance
        * 0.01f);
}

void render_floor(sfml_t *sfml)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    texture_t *floor_texture = &sfml->game->floor_texture;
    int horizon = window_size.y / 2 + sfml->game->player->bob_offset;
    float distance_proj_plane = (window_size.y / 2) / tan(FOV / 2);
    sfVertexArray *floor_vertices = create_vertex_array();
    sfRenderStates states;
    triangle_params_t params;

    params.vertices = floor_vertices;
    for (unsigned int y = horizon + 1; y < window_size.y; y += 1) {
        init_floor_params(&params, y, horizon, distance_proj_plane);
        params.y = y;
        render_row(params, window_size, sfml);
    }
    states = (sfRenderStates){ .blendMode = sfBlendAlpha, .transform =
        sfTransform_Identity, .texture = floor_texture->texture, .shader = NULL
    };
    sfRenderWindow_drawVertexArray(sfml->window, floor_vertices, &states);
    sfVertexArray_destroy(floor_vertices);
}
