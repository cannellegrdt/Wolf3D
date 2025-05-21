/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** events_options.c
*/

#include "wolf3d.h"

void events_options(sfml_t *sfml)
{
    sfVector2i m_pos = sfMouse_getPositionRenderWindow(sfml->window);

    if (sfml->event.type == sfEvtMouseButtonPressed &&
        sfMouse_isButtonPressed(sfMouseLeft)) {
        if (sfFloatRect_contains(&sfml->menu->options->exit->bounds,
            m_pos.x, m_pos.y)) {
            play_sound(sfml, "menu_cancel", 100);
            switch_menu_substate(sfml, (switch_menu_substate_args_t)
                {MAIN, &update_menu, &events_menu});
        }
    }
    if (sfml->event.type == sfEvtKeyPressed &&
        sfKeyboard_isKeyPressed(sfKeyEscape)) {
        play_sound(sfml, "menu_cancel", 100);
        switch_menu_substate(sfml, (switch_menu_substate_args_t)
            {MAIN, &update_menu, &events_menu});
    }
}
