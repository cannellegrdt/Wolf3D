/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** main.c
*/

#include "wolf3d.h"

int main(void)
{
    sfml_t sfml = {0};

    init_sfml(&sfml);
    while (sfRenderWindow_isOpen(sfml.window)) {
        while (sfRenderWindow_pollEvent(sfml.window, &sfml.event))
            events(&sfml);
        sfRenderWindow_clear(sfml.window, sfBlack);
        draw(&sfml);
        update(&sfml);
        sfRenderWindow_display(sfml.window);
    }
    free_sfml(&sfml);
    return 0;
}
