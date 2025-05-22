/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** window_size.c
*/

#include "wolf3d.h"

static float get_responsive_margin_left(sfml_t *sfml)
{
    return LEFT_MARGIN * sfml->window_size->scale_factor_x;
}

static float get_responsive_margin_right(sfml_t *sfml)
{
    return RIGHT_MARGIN * sfml->window_size->scale_factor_x;
}

static float get_responsive_spacing(sfml_t *sfml)
{
    return SPACING * sfml->window_size->scale_factor_y;
}

static float get_responsive_start_y(sfml_t *sfml)
{
    return START_Y * sfml->window_size->scale_factor_y;
}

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

void update_main_menu_positions(sfml_t *sfml)
{
    if (!sfml->menu || !sfml->menu->doom_sprite)
        return;

    float scale = get_scale_factor(sfml);
    
    sfSprite_setScale(sfml->menu->doom_sprite, (sfVector2f){4.75f * scale, 5.75f * scale});
    sfSprite_setPosition(sfml->menu->doom_sprite,
        (sfVector2f){get_centered_x(sfml, sfml->menu->doom_sprite) - 5 * scale, 10 * scale});
    if (sfml->menu->skull_sheet)
        sfSprite_setScale(sfml->menu->skull_sheet->sprite, (sfVector2f){3.5f * scale, 4.0f * scale});
    if (sfml->menu->start_b) {
        sfSprite_setScale(sfml->menu->start_b->sprite, (sfVector2f){4.6f * scale, 5.0f * scale});
        sfSprite_setPosition(sfml->menu->start_b->sprite, (sfVector2f){
            sfSprite_getPosition(sfml->menu->doom_sprite).x + 5 * scale,
            450 * sfml->window_size->scale_factor_y
        });
        sfml->menu->start_b->bounds = sfSprite_getGlobalBounds(sfml->menu->start_b->sprite);
    }
    if (sfml->menu->options_b) {
        sfSprite_setScale(sfml->menu->options_b->sprite, (sfVector2f){4.6f * scale, 5.0f * scale});
        sfSprite_setPosition(sfml->menu->options_b->sprite, (sfVector2f){
            sfSprite_getPosition(sfml->menu->doom_sprite).x + 5 * scale,
            (450 + 120) * sfml->window_size->scale_factor_y
        });
        sfml->menu->options_b->bounds = sfSprite_getGlobalBounds(sfml->menu->options_b->sprite);
    }
    if (sfml->menu->exit_b) {
        sfSprite_setScale(sfml->menu->exit_b->sprite, (sfVector2f){4.6f * scale, 5.0f * scale});
        sfSprite_setPosition(sfml->menu->exit_b->sprite, (sfVector2f){
            sfSprite_getPosition(sfml->menu->doom_sprite).x + 5 * scale,
            (450 + 240) * sfml->window_size->scale_factor_y
        });
        sfml->menu->exit_b->bounds = sfSprite_getGlobalBounds(sfml->menu->exit_b->sprite);
    }
    if (sfml->menu->back_b) {
        sfSprite_setScale(sfml->menu->back_b->sprite, (sfVector2f){3.5f * scale, 3.5f * scale});
        sfml->menu->back_b->bounds = sfSprite_getGlobalBounds(sfml->menu->back_b->sprite);
    }
    if (sfml->menu->skull_sheet && sfml->menu->start_b) {
        sfSprite_setPosition(sfml->menu->skull_sheet->sprite, (sfVector2f){
            sfSprite_getPosition(sfml->menu->start_b->sprite).x - 100 * scale,
            sfSprite_getPosition(sfml->menu->start_b->sprite).y
        });
    }
}

void update_menu_background(sfml_t *sfml)
{
    if (!sfml->menu || !sfml->menu->bg_sprite)
        return;

    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    sfVector2u texture_size = sfTexture_getSize(sfml->menu->bg_texture);
    float scale_x = (float)window_size.x / texture_size.x;
    float scale_y = (float)window_size.y / texture_size.y;
    float scale = (scale_x < scale_y) ? scale_x : scale_y;

    sfSprite_setScale(sfml->menu->bg_sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sfml->menu->bg_sprite, (sfVector2f){
        (window_size.x - (texture_size.x * scale)) / 2,
        (window_size.y - (texture_size.y * scale)) / 2
    });
}

void update_options_menu_positions(sfml_t *sfml)
{
    if (!sfml->menu || !sfml->menu->options)
        return;

    options_t *opt = sfml->menu->options;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float scale = get_scale_factor(sfml);
    float left_margin = get_responsive_margin_left(sfml);
    float right_margin = get_responsive_margin_right(sfml);
    float start_y = get_responsive_start_y(sfml);
    float spacing = get_responsive_spacing(sfml);

    if (opt->fullscreen_label) {
        sfSprite_setScale(opt->fullscreen_label->sprite, (sfVector2f){4.75f * scale, 4.75f * scale});
        sfSprite_setPosition(opt->fullscreen_label->sprite, (sfVector2f){left_margin, start_y});
        opt->fullscreen_label->bounds = sfSprite_getGlobalBounds(opt->fullscreen_label->sprite);
    }
    float minus_x = window_size.x - right_margin - 100 * scale;
    if (opt->fullscreen_yes) {
        sfSprite_setScale(opt->fullscreen_yes->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        sfSprite_setPosition(opt->fullscreen_yes->sprite, (sfVector2f){minus_x, start_y});
        opt->fullscreen_yes->bounds = sfSprite_getGlobalBounds(opt->fullscreen_yes->sprite);
    }
    if (opt->fullscreen_no) {
        sfSprite_setScale(opt->fullscreen_no->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        sfSprite_setPosition(opt->fullscreen_no->sprite, (sfVector2f){minus_x, start_y});
        opt->fullscreen_no->bounds = sfSprite_getGlobalBounds(opt->fullscreen_no->sprite);
    }
    float sfx_y = start_y + spacing;
    if (opt->sfx_label) {
        sfSprite_setScale(opt->sfx_label->sprite, (sfVector2f){4.75f * scale, 4.75f * scale});
        sfSprite_setPosition(opt->sfx_label->sprite, (sfVector2f){left_margin, sfx_y});
        opt->sfx_label->bounds = sfSprite_getGlobalBounds(opt->sfx_label->sprite);
    }
    if (opt->sfx_minus) {
        sfSprite_setScale(opt->sfx_minus->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        sfSprite_setPosition(opt->sfx_minus->sprite, (sfVector2f){minus_x, sfx_y});
        opt->sfx_minus->bounds = sfSprite_getGlobalBounds(opt->sfx_minus->sprite);
    }
    float percent_x = minus_x + (opt->sfx_minus ? sfSprite_getGlobalBounds(opt->sfx_minus->sprite).width : 0) + 30 * scale;
    for (int i = 0; i <= 10; i++) {
        if (opt->sfx_volume_text[i]) {
            sfSprite_setScale(opt->sfx_volume_text[i]->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
            sfSprite_setPosition(opt->sfx_volume_text[i]->sprite, (sfVector2f){percent_x, sfx_y});
            opt->sfx_volume_text[i]->bounds = sfSprite_getGlobalBounds(opt->sfx_volume_text[i]->sprite);
        }
    }
    if (opt->sfx_plus) {
        sfSprite_setScale(opt->sfx_plus->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        position_plus_button(opt->sfx_volume_text[opt->sfx_volume], opt->sfx_plus, opt->sfx_volume);
    }
    float music_y = start_y + spacing * 2;
    if (opt->music_label) {
        sfSprite_setScale(opt->music_label->sprite, (sfVector2f){4.75f * scale, 4.75f * scale});
        sfSprite_setPosition(opt->music_label->sprite, (sfVector2f){left_margin, music_y});
        opt->music_label->bounds = sfSprite_getGlobalBounds(opt->music_label->sprite);
    }
    if (opt->music_minus) {
        sfSprite_setScale(opt->music_minus->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        sfSprite_setPosition(opt->music_minus->sprite, (sfVector2f){minus_x, music_y});
        opt->music_minus->bounds = sfSprite_getGlobalBounds(opt->music_minus->sprite);
    }
    for (int i = 0; i <= 10; i++) {
        if (opt->music_volume_text[i]) {
            sfSprite_setScale(opt->music_volume_text[i]->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
            sfSprite_setPosition(opt->music_volume_text[i]->sprite, (sfVector2f){percent_x, music_y});
            opt->music_volume_text[i]->bounds = sfSprite_getGlobalBounds(opt->music_volume_text[i]->sprite);
        }
    }
    if (opt->music_plus) {
        sfSprite_setScale(opt->music_plus->sprite, (sfVector2f){1.2f * scale, 1.2f * scale});
        position_plus_button(opt->music_volume_text[opt->music_volume], opt->music_plus, opt->music_volume);
    }
    if (opt->exit) {
        sfSprite_setScale(opt->exit->sprite, (sfVector2f){4.75f * scale, 4.75f * scale});
        float centered_x = (window_size.x - sfSprite_getGlobalBounds(opt->exit->sprite).width) / 2.0f;
        sfSprite_setPosition(opt->exit->sprite, (sfVector2f){centered_x, start_y + spacing * 3});
        opt->exit->bounds = sfSprite_getGlobalBounds(opt->exit->sprite);
    }
}

void handle_window_resize(sfml_t *sfml)
{
    sfVector2u new_size = sfRenderWindow_getSize(sfml->window);

    update_window_size(sfml, new_size.x, new_size.y);
    if (sfml->game && sfml->game->cameras) {
        if (sfml->game->cameras->camGame && sfml->game->game_substate == NORMAL) {
            sfView_setSize(sfml->game->cameras->camGame, (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camGame,
                (sfVector2f){new_size.x / 2, (new_size.y / 2) + PLAYER_HEIGHT});
        }
        if (sfml->game->cameras->camHUD) {
            sfView_setSize(sfml->game->cameras->camHUD, (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camHUD, (sfVector2f){new_size.x / 2, new_size.y / 2});
        }
        if (sfml->game->cameras->camMenu) {
            sfView_setSize(sfml->game->cameras->camMenu, (sfVector2f){new_size.x, new_size.y});
            sfView_setCenter(sfml->game->cameras->camMenu, (sfVector2f){new_size.x / 2, new_size.y / 2});
        }
    }
    if (sfml->game && sfml->game->hud) {
        free_hud(sfml);
        init_hud(sfml);
    }
    if (sfml->game && sfml->game->weapons) {
        float new_scale = get_scale_factor(sfml);
        for (int i = 0; i < WEAPONS_AMOUNT; i++) {
            if (sfml->game->weapons[i] && sfml->game->weapons[i]->sheet) {
                weapon_t *weapon = sfml->game->weapons[i];
                sfSprite_setScale(weapon->sheet->sprite, 
                    (sfVector2f){4.0f * new_scale, 4.0f * new_scale});
                sfVector2f new_pos = calculate_weapon_position(sfml, weapon);
                sfSprite_setPosition(weapon->sheet->sprite, new_pos);
                weapon->base_x = new_pos.x;
                weapon->base_y = new_pos.y;
            }
        }
    }
    if (sfml->menu) {
        update_menu_background(sfml);
        update_main_menu_positions(sfml);
        if (sfml->menu->options)
            update_options_menu_positions(sfml);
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
    return fminf(sfml->window_size->scale_factor_x,
        sfml->window_size->scale_factor_y);
}

void free_window_size(sfml_t *sfml)
{
    if (!sfml->window_size)
        return;
    free(sfml->window_size);
    sfml->window_size = NULL;
}
