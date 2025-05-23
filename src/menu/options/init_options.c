/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_options.c
*/

#include "wolf3d.h"

menu_button_t *create_button_with_scale(char const *texture_path, float scale)
{
    menu_button_t *button = salloc(sizeof(menu_button_t));

    button->texture = sfTexture_createFromFile(image(texture_path), NULL);
    button->sprite = sfSprite_create();
    sfSprite_setTexture(button->sprite, button->texture, sfTrue);
    sfSprite_setScale(button->sprite, (sfVector2f){scale, scale});
    button->bounds = sfSprite_getGlobalBounds(button->sprite);
    return button;
}

static void init_fullscreen_options(sfml_t *sfml, float y_position,
    float left_margin, float right_margin)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);

    sfml->menu->options->fullscreen_label = create_button_with_scale(
        "o_fullscreen", 4.75);
    sfml->menu->options->fullscreen_yes = create_button_with_scale("o_yes",
        1.2);
    sfml->menu->options->fullscreen_no = create_button_with_scale("o_no", 1.2);
    sfSprite_setPosition(sfml->menu->options->fullscreen_label->sprite,
        (sfVector2f){left_margin, y_position});
    sfSprite_setPosition(sfml->menu->options->fullscreen_yes->sprite,
        (sfVector2f){window_size.x - right_margin, y_position});
    sfSprite_setPosition(sfml->menu->options->fullscreen_no->sprite,
        (sfVector2f){window_size.x - right_margin, y_position});
    sfml->menu->options->fullscreen_label->bounds =
    sfSprite_getGlobalBounds(sfml->menu->options->fullscreen_label->sprite);
    sfml->menu->options->fullscreen_yes->bounds =
    sfSprite_getGlobalBounds(sfml->menu->options->fullscreen_yes->sprite);
    sfml->menu->options->fullscreen_no->bounds =
    sfSprite_getGlobalBounds(sfml->menu->options->fullscreen_no->sprite);
    sfml->menu->options->is_fullscreen = 0;
}

static void calculate_button_positions(sfml_t *sfml, float *start_x,
    float button_spacing)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float total_width = sfSprite_getGlobalBounds(
        sfml->menu->options->save_button->sprite).width +
        sfSprite_getGlobalBounds(
        sfml->menu->options->load_button->sprite).width + button_spacing;

    *start_x = (window_size.x - total_width) / 2.0f;
}

static void position_load_button(sfml_t *sfml, float start_x,
    float button_spacing)
{
    float load_x = start_x +
        sfSprite_getGlobalBounds(sfml->menu->options->save_button->sprite).
        width + button_spacing;

    sfSprite_setPosition(sfml->menu->options->load_button->sprite,
        (sfVector2f){load_x, START_Y + SPACING * 3});
    sfml->menu->options->load_button->bounds = sfSprite_getGlobalBounds(
        sfml->menu->options->load_button->sprite);
}

static void init_save_load_buttons(sfml_t *sfml)
{
    float scale = get_scale_factor(sfml);
    float button_spacing = 250.0f * scale;
    float start_x;

    sfml->menu->options->save_button = create_button_with_scale("o_save",
        4.75);
    sfml->menu->options->load_button = create_button_with_scale("o_load",
        4.75);
    calculate_button_positions(sfml, &start_x, button_spacing);
    sfSprite_setPosition(sfml->menu->options->save_button->sprite,
        (sfVector2f){start_x, START_Y + SPACING * 3});
    sfml->menu->options->save_button->bounds = sfSprite_getGlobalBounds(
        sfml->menu->options->save_button->sprite);
    position_load_button(sfml, start_x, button_spacing);
}

static void init_exit_and_finalize(sfml_t *sfml)
{
    sfVector2u window_size;
    float centered_x;

    sfml->menu->options->exit = create_button_with_scale("o_exit", 4.75);
    window_size = sfRenderWindow_getSize(sfml->window);
    centered_x = (window_size.x - sfSprite_getGlobalBounds(
        sfml->menu->options->exit->sprite).width) / 2.0f;
    sfSprite_setPosition(sfml->menu->options->exit->sprite,
        (sfVector2f){centered_x, START_Y + SPACING * 4});
    sfml->menu->options->exit->bounds = sfSprite_getGlobalBounds(
        sfml->menu->options->exit->sprite);
    set_music_volume(sfml, sfml->menu->options->music_volume * 10);
    set_sfx_volume(sfml, sfml->menu->options->sfx_volume * 10);
}

void init_options(sfml_t *sfml)
{
    sfml->menu->options = salloc(sizeof(options_t));
    init_fullscreen_options(sfml, START_Y, LEFT_MARGIN, RIGHT_MARGIN);
    init_volume_options(sfml);
    init_save_load_buttons(sfml);
    init_exit_and_finalize(sfml);
}
