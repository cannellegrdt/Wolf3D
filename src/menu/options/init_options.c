/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_options.c
*/

#include "wolf3d.h"

void position_plus_button(menu_button_t *percentage,
    menu_button_t *plus_button, int volume)
{
    float percent_x;
    float y_position;
    float scale;
    float plus_x;

    if (!percentage || !plus_button)
        return;
    percent_x = sfSprite_getPosition(percentage->sprite).x;
    y_position = sfSprite_getPosition(percentage->sprite).y;
    scale = sfSprite_getScale(percentage->sprite).x;
    if (volume == 10)
        plus_x = percent_x + 220 * scale;
    else if (volume >= 1 && volume <= 9)
        plus_x = percent_x + 200 * scale;
    else
        plus_x = percent_x + 130 * scale;
    sfSprite_setPosition(plus_button->sprite,
        (sfVector2f){plus_x, y_position});
    plus_button->bounds = sfSprite_getGlobalBounds(plus_button->sprite);
}

static menu_button_t *create_button_with_scale(
    char const *texture_path, float scale)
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

static void create_volume_elements(volume_controls_params_t *params)
{
    const char *volume_names[] = {
        "zero", "ten", "twenty", "thirty", "forty", "fifty",
        "sixty", "seventy", "eighty", "ninety", "hundred"
    };

    *(params->label) = create_button_with_scale(params->label_name, 4.75);
    *(params->minus) = create_button_with_scale("o_minus", 1.2);
    *(params->plus) = create_button_with_scale("o_plus", 1.2);
    for (int i = 0; i <= 10; i++)
        params->volume_text[i] = create_button_with_scale(volume_names[i],
            1.2);
}

static void position_volume_elements(sfml_t *sfml,
    volume_controls_params_t *params)
{
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float minus_x = window_size.x - RIGHT_MARGIN - 100;
    float percent_x = minus_x + sfSprite_getGlobalBounds(
        (*(params->minus))->sprite).width + 30;

    sfSprite_setPosition((*(params->label))->sprite,
        (sfVector2f){LEFT_MARGIN, params->y_position});
    sfSprite_setPosition((*(params->minus))->sprite,
        (sfVector2f){minus_x, params->y_position});
    for (int i = 0; i <= 10; i++) {
        sfSprite_setPosition(params->volume_text[i]->sprite,
            (sfVector2f){percent_x, params->y_position});
        params->volume_text[i]->bounds = sfSprite_getGlobalBounds(
            params->volume_text[i]->sprite);
    }
}

static void finalize_volume_controls(volume_controls_params_t *params)
{
    *(params->volume_value) = 5;
    position_plus_button(params->volume_text[*(params->volume_value)],
        *(params->plus), *(params->volume_value));
    (*(params->label))->bounds = sfSprite_getGlobalBounds(
        (*(params->label))->sprite);
    (*(params->minus))->bounds = sfSprite_getGlobalBounds(
        (*(params->minus))->sprite);
    (*(params->plus))->bounds = sfSprite_getGlobalBounds(
        (*(params->plus))->sprite);
}

static void init_volume_controls(sfml_t *sfml,
    volume_controls_params_t *params)
{
    create_volume_elements(params);
    position_volume_elements(sfml, params);
    finalize_volume_controls(params);
}

static void init_volume_options(sfml_t *sfml)
{
    volume_controls_params_t sfx_params = {
        .label = &sfml->menu->options->sfx_label,
        .minus = &sfml->menu->options->sfx_minus,
        .plus = &sfml->menu->options->sfx_plus,
        .volume_text = sfml->menu->options->sfx_volume_text,
        .label_name = "o_sfx", .y_position = START_Y + SPACING,
        .volume_value = &sfml->menu->options->sfx_volume,
    };
    volume_controls_params_t music_params = {
        .label = &sfml->menu->options->music_label,
        .minus = &sfml->menu->options->music_minus,
        .plus = &sfml->menu->options->music_plus,
        .volume_text = sfml->menu->options->music_volume_text,
        .label_name = "o_music", .y_position = START_Y + SPACING * 2,
        .volume_value = &sfml->menu->options->music_volume,
    };

    init_volume_controls(sfml, &sfx_params);
    init_volume_controls(sfml, &music_params);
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
        (sfVector2f){centered_x, START_Y + SPACING * 3});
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
    init_exit_and_finalize(sfml);
}
