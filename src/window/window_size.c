/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** window_size.c
*/

#include "wolf3d.h"

void init_window_size(sfml_t *sfml)
{
    sfml->window_size = salloc(sizeof(window_size_t));
    sfml->window_size->width = WINDOW_WIDTH;
    sfml->window_size->height = WINDOW_HEIGHT;
    sfml->window_size->initial_width = WINDOW_WIDTH;
    sfml->window_size->initial_height = WINDOW_HEIGHT;
    sfml->window_size->scale_factor_x = 1.0f;
    sfml->window_size->scale_factor_y = 1.0f;
}

void update_window_size(sfml_t *sfml, unsigned int new_width,
    unsigned int new_height)
{
    if (!sfml->window_size)
        return;
    if (new_width < 800)
        new_width = 800;
    if (new_height < 600)
        new_height = 600;
    sfml->window_size->width = new_width;
    sfml->window_size->height = new_height;
    sfml->window_size->scale_factor_x = (float)new_width /
        sfml->window_size->initial_width;
    sfml->window_size->scale_factor_y = (float)new_height /
        sfml->window_size->initial_height;
}

void handle_window_resize(sfml_t *sfml)
{
    sfVector2u new_size = sfRenderWindow_getSize(sfml->window);

    update_window_size(sfml, new_size.x, new_size.y);
    if (sfml->game && sfml->game->cameras) {
        if (sfml->game->cameras->camGame &&
            sfml->game->game_substate == NORMAL) {
            sfView_setSize(sfml->game->cameras->camGame,
                (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camGame,
                (sfVector2f){new_size.x / 2,
                    (new_size.y / 2) + PLAYER_HEIGHT});
        }
        if (sfml->game->cameras->camHUD) {
            sfView_setSize(sfml->game->cameras->camHUD,
                (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camHUD,
                (sfVector2f){new_size.x / 2, new_size.y / 2});
        }
        if (sfml->game->cameras->camMenu) {
            sfView_setSize(sfml->game->cameras->camMenu,
                (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camMenu,
                (sfVector2f){new_size.x / 2, new_size.y / 2});
        }
    }
    if (sfml->game && sfml->game->hud) {
        free_hud(sfml);
        init_hud(sfml);
    }
    if (sfml->game && sfml->game->weapons) {
        for (int i = 0; i < WEAPONS_AMOUNT; i++) {
            if (sfml->game->weapons[i] && sfml->game->weapons[i]->sheet) {
                weapon_t *weapon = sfml->game->weapons[i];
                sfSprite_setPosition(weapon->sheet->sprite, (sfVector2f){
                    get_centered_x(sfml, weapon->sheet->sprite) -
                        get_x_weapon_offset(weapon->type) * sfml->window_size->scale_factor_x,
                    sfSprite_getPosition(sfml->game->hud->stbar).y -
                        weapon->sheet->height * 3.65f * sfml->window_size->scale_factor_y -
                        get_y_weapon_offset(weapon->type) * sfml->window_size->scale_factor_y
                });
                weapon->base_x = sfSprite_getPosition(weapon->sheet->sprite).x;
                weapon->base_y = sfSprite_getPosition(weapon->sheet->sprite).y;
            }
        }
    }
}

void scale_position(sfml_t *sfml, sfVector2f *position)
{
    if (!sfml->window_size)
        return;
    position->x *= sfml->window_size->scale_factor_x;
    position->y *= sfml->window_size->scale_factor_y;
}

void scale_size(sfml_t *sfml, sfVector2f *size)
{
    if (!sfml->window_size)
        return;
    size->x *= sfml->window_size->scale_factor_x;
    size->y *= sfml->window_size->scale_factor_y;
}

float get_scale_factor(sfml_t *sfml)
{
    if (!sfml->window_size)
        return 1.0f;
    return (sfml->window_size->scale_factor_x + sfml->window_size->scale_factor_y) / 2.0f;
}

void free_window_size(sfml_t *sfml)
{
    if (!sfml->window_size)
        return;
    free(sfml->window_size);
    sfml->window_size = NULL;
}
