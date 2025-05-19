/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_options.c
*/

#include "wolf3d.h"

void init_options(sfml_t *sfml)
{
    sfml->menu->options = salloc(sizeof(options_t));
    sfml->menu->options->exit = create_menu_button(sfml, "o_exit", 0);
}
