/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** free_mini_map.c
*/

#include "wolf3d.h"

void free_mini_map(sfml_t *sfml)
{
    mini_map_t *mini_map = sfml->game->mini_map;

    sfRectangleShape_destroy(mini_map->background);
    sfRectangleShape_destroy(mini_map->wall_tile);
    sfSprite_destroy(mini_map->player_marker);
    sfTexture_destroy(mini_map->player_marker_texture);
    sfText_destroy(mini_map->title);
    free(mini_map);
}
