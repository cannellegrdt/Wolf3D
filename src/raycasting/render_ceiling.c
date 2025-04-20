/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** render_ceiling.c
*/

#include "wolf3d.h"

void render_ceiling(sfml_t *sfml)
{
    sfTexture *ceiling_texture = sfTexture_createFromFile(image("ceiling"),
        NULL);
    sfSprite *ceiling = sfSprite_create();
    sfVector2u tex_size = sfTexture_getSize(ceiling_texture);
    sfVector2f scale = {
        (float)WINDOW_WIDTH / tex_size.x,
        (float)(WINDOW_HEIGHT / 2) / tex_size.y
    };

    sfTexture_setSmooth(ceiling_texture, sfFalse);
    sfSprite_setTexture(ceiling, ceiling_texture, sfTrue);
    sfSprite_setScale(ceiling, scale);
    sfSprite_setPosition(ceiling, (sfVector2f){0, 0});
    sfRenderWindow_drawSprite(sfml->window, ceiling, NULL);
    sfSprite_destroy(ceiling);
    sfTexture_destroy(ceiling_texture);
}
