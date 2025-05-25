/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** animate_doom_guy.c
*/

#include "wolf3d.h"

static int get_face_column(sfml_t *sfml, int frame, int row, int col)
{
    (void) sfml;
    if (row == 5)
        return (0);
    return ((col + frame) % 3 + 3);
}

static void update_doomguy_anim_frame(sfml_t *sfml, int row, float anim_speed)
{
    hud_t *hud = sfml->game->hud;

    if (hud->special_mode) {
        update_special_anim(sfml, &hud->special_mode, hud->special_clock);
    } else
        update_normal_anim(sfml, row, anim_speed);
}

static sfIntRect get_doomguy_rect(int col, int row, int face_width,
    int face_height)
{
    sfIntRect rect;

    rect.left = col * face_width;
    rect.top = row * face_height;
    rect.width = face_width;
    rect.height = face_height;
    return (rect);
}

static sfVector2f get_doomguy_draw_pos(sfRenderWindow *window, int face_width,
    int face_height, float scale)
{
    sfVector2u window_size;
    float x;
    float y;
    sfVector2f pos;

    window_size = sfRenderWindow_getSize(window);
    x = window_size.x / 2.0f - (face_width * scale) / 2.0f;
    y = window_size.y - 75.0f - (face_height * scale) / 2.0f;
    pos.x = x;
    pos.y = y;
    return (pos);
}

void trigger_special_animation(sfml_t *sfml)
{
    sfml->game->hud->special_mode = 1;
    sfml->game->hud->doomguy_anim_frame = 2;
    sfClock_restart(sfml->game->hud->special_clock);
}

void setup_special_clock(sfml_t *sfml)
{
    if (!sfml->game->hud->special_clock) {
        sfml->game->hud->special_clock = sfClock_create();
        sfml->game->hud->special_mode = 0;
    }
}

void setup_doomguy_sprite(sfml_t *sfml, sfIntRect rect, sfVector2f pos,
    float scale)
{
    sfSprite_setTexture(sfml->game->hud->doom_guy,
        sfml->game->hud->doom_sprite_texture, sfTrue);
    sfSprite_setTextureRect(sfml->game->hud->doom_guy, rect);
    sfSprite_setPosition(sfml->game->hud->doom_guy, pos);
    sfSprite_setScale(sfml->game->hud->doom_guy, (sfVector2f){scale, scale});
}

static void prepare_doomguy_anim(sfml_t *sfml, int *row, int *col,
    float *scale)
{
    *row = sfml->game->hud->doomguy_face_row;
    *col = sfml->game->hud->doomguy_face_column;
    *scale = 0.8f;
    setup_special_clock(sfml);
}

static void draw_doomguy_anim(sfml_t *sfml, int row, int col, float scale)
{
    const int face_width = 146;
    const int face_height = 187;
    const float anim_speed = 2.0f;
    int frame;
    sfIntRect rect;
    sfVector2f pos;

    update_doomguy_anim_frame(sfml, row, anim_speed);
    frame = sfml->game->hud->doomguy_anim_frame;
    col = get_face_column(sfml, frame, row, col);
    rect = get_doomguy_rect(col, row, face_width, face_height);
    pos = get_doomguy_draw_pos(sfml->window, face_width, face_height, scale);
    setup_doomguy_sprite(sfml, rect, pos, scale);
}

void animate_doom_guy(sfml_t *sfml)
{
    int row;
    int col;
    float scale;

    prepare_doomguy_anim(sfml, &row, &col, &scale);
    draw_doomguy_anim(sfml, row, col, scale);
}
