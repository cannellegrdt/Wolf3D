/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** events_game.c
*/

#include "wolf3d.h"

int will_collide_with_wall(sfml_t *sfml, float new_x, float new_y)
{
    float padding = 20.0f;
    int map_x;
    int map_y;

    if (new_x < padding || new_x >= MAP_WIDTH * TILE_SIZE - padding ||
        new_y < padding || new_y >= MAP_HEIGHT * TILE_SIZE - padding) {
        return 1;
    }
    map_x = (int)(new_x / TILE_SIZE);
    map_y = (int)(new_y / TILE_SIZE);
    if (sfml->game->map[map_y][map_x] != 0)
        return 1;
    return 0;
}

void game_key_events(sfml_t *sfml)
{
    if (sfml->event.key.code == sfKeyEscape) {
        if (sfml->game->game_substate == MINI_MAP)
            toggle_mini_map(sfml);
        else {
            play_sound(sfml, "menu_cancel", 100);
            change_bg_sprite(sfml);
            switch_state(sfml, MENU, &update_menu, &events_menu);
            return;
        }
    }
    if (sfml->event.key.code == sfKeyR)
        reset_map(sfml);
    if (sfml->event.key.code == sfKeyTab) {
        render_mini_map(sfml);
        toggle_mini_map(sfml);
    }
    if (sfml->event.key.code == sfKeyRControl)
        sfml->game->player->always_run = !sfml->game->player->always_run;
}

void game_events(sfml_t *sfml)
{
    if (sfml->event.type == sfEvtKeyPressed)
        game_key_events(sfml);
    if (sfml->event.type == sfEvtMouseWheelScrolled)
        mini_map_zoom(sfml);
}
