/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** switch_state.c
*/

#include "wolf3d.h"

void switch_state(sfml_t *sfml, enum gamestate state,
    void (*upd)(sfml_t *sfml), void (*evnt)(sfml_t *sfml))
{
    sfml->update_func = upd;
    sfml->events_func = evnt;
    sfml->state = state;
    if (state == GAME)
        sfml->clocks->deltaTime = 100.0f;
    sfRenderWindow_setMouseCursorVisible(sfml->window, (state == MENU));
}

void switch_menu_substate(sfml_t *sfml, enum menu_substate substate,
    void (*upd)(sfml_t *sfml), void (*evnt)(sfml_t *sfml))
{
    sfml->update_func = upd;
    sfml->events_func = evnt;
    sfml->menu->menu_substate = substate;
}
