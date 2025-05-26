/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** game_over.c
*/

#include "wolf3d.h"

void game_over(sfml_t *sfml)
{
    play_sound(sfml, rand() % 2 == 0 ? "death1" : "death2", 100);
    sfml->menu->game_started = 1;
    switch_state(sfml, (switch_state_args_t)
        {MENU, &update_menu, &events_menu});
    reset_game(sfml);
    handle_transition_state(sfml);
    switch_state(sfml, (switch_state_args_t)
        {GAME, &update_game, &game_events});
}
