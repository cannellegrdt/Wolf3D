/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** animate_doom_guy.c
*/

#include "wolf3d.h"

static int get_face_column(sfml_t *sfml, int frame, int row, int col)
{
    float angle = sfml->game->player->angle;

    if (row == 5)
        return (0);
    if ((angle > PI / 2) && (angle < 3 * PI / 2))
        return (5);
    if ((angle < PI / 2) || (angle > 3 * PI / 2))
        return (4);
    return ((col + frame) % 6);
}

static void update_doomguy_anim_frame(sfml_t *sfml, int row, float anim_speed)
{
    int frame = sfml->game->hud->doomguy_anim_frame;
    sfClock *clock = sfml->game->hud->doomguy_anim_clock;

    if (sfTime_asSeconds(sfClock_getElapsedTime(clock)) > anim_speed) {
        sfml->game->hud->doomguy_anim_frame = (row < 5) ? (frame + 1) % 6 : 0;
        sfClock_restart(clock);
    }
}

static sfIntRect get_doomguy_rect(int col, int row, int face_width,
    int face_height)
{
    return ((sfIntRect){col * face_width, row * face_height, face_width,
        face_height});
}

static sfVector2f get_doomguy_draw_pos(sfRenderWindow *window, int face_width,
    int face_height, float scale)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    float x = window_size.x / 2.0f - (face_width * scale) / 2.0f;
    float y = window_size.y - 100.0f - (face_height * scale) / 2.0f;

    return ((sfVector2f){x, y});
}

void animate_doom_guy(sfml_t *sfml)
{
    const int face_width = 147;
    const int face_height = 185;
    const float anim_speed = 0.4f;
    int row = sfml->game->hud->doomguy_face_row;
    int col = sfml->game->hud->doomguy_face_column;
    int frame;
    float scale = 1.0f;
    sfIntRect rect;
    sfVector2f pos;

    update_doomguy_anim_frame(sfml, row, anim_speed);
    frame = sfml->game->hud->doomguy_anim_frame;
    col = get_face_column(sfml, frame, row, col);
    rect = get_doomguy_rect(col, row, face_width, face_height);
    sfSprite_setTexture(sfml->game->hud->doom_guy,
        sfml->game->hud->doom_sprite_texture, sfTrue);
    sfSprite_setTextureRect(sfml->game->hud->doom_guy, rect);
    pos = get_doomguy_draw_pos(sfml->window, face_width, face_height, scale);
    sfSprite_setPosition(sfml->game->hud->doom_guy, pos);
    sfSprite_setScale(sfml->game->hud->doom_guy, (sfVector2f){scale, scale});
}
