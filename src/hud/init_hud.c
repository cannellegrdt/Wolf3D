/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_hud.c
*/

#include "wolf3d.h"

static float get_scale_factor2(sfRenderWindow *window, sfTexture *texture)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfVector2u texture_size = sfTexture_getSize(texture);

    return ((float) window_size.x / texture_size.x);
}

static sfVector2f get_stbar_position(sfRenderWindow *window,
    sfTexture *texture, float scale)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfVector2u texture_size = sfTexture_getSize(texture);

    return ((sfVector2f){0, window_size.y - texture_size.y * scale});
}

void init_stbar(sfml_t *sfml)
{
    sfTexture *texture = sfTexture_createFromFile(image("stbar"), NULL);
    sfSprite *sprite = sfSprite_create();
    float scale = get_scale_factor2(sfml->window, texture);
    sfVector2f pos = get_stbar_position(sfml->window, texture, scale);

    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setScale(sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sprite, pos);
    sfml->game->hud->stbar_texture = texture;
    sfml->game->hud->stbar = sprite;
}

static sfVector2f get_doomguy_position(sfRenderWindow *window,
    sfTexture *stbar_tex, sfTexture *doomguy_tex, float scale)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfVector2u stbar_size = sfTexture_getSize(stbar_tex);
    sfVector2u face_size = sfTexture_getSize(doomguy_tex);
    float x = window_size.x / 2.0f - (face_size.x * scale) / 2.0f;
    float y = window_size.y - stbar_size.y * scale
        + (stbar_size.y * scale - face_size.y * scale) / 2.0f;

    return ((sfVector2f){x, y});
}

void init_doom_guy(sfml_t *sfml)
{
    sfTexture *texture = sfTexture_createFromFile(image("doomguy"), NULL);
    sfSprite *sprite = sfSprite_create();
    float scale =
        get_scale_factor2(sfml->window, sfml->game->hud->stbar_texture);
    sfVector2f pos = get_doomguy_position(sfml->window,
        sfml->game->hud->stbar_texture, texture, scale);

    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setScale(sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sprite, pos);
    sfml->game->hud->doom_guy_texture = texture;
    sfml->game->hud->doom_guy = sprite;
}

void init_hud(sfml_t *sfml)
{
    sfml->game->hud = salloc(sizeof(hud_t));
    memset(sfml->game->hud, 0, sizeof(hud_t));
    sfml->game->hud->doomguy_anim_frame = 0;
    sfml->game->hud->doomguy_anim_clock = sfClock_create();
    init_stbar(sfml);
    init_doom_guy(sfml);
    sfml->game->hud->doom_sprite_texture =
        sfTexture_createFromFile("assets/images/doom_sprite.png", NULL);
    sfml->fonts->doom_ui = sfFont_createFromFile("assets/fonts/doom.ttf");
    if (!sfml->fonts->doom_ui) {
        fprintf(stderr, "Failed to load doom.ttf\n");
        exit(84);
    }
}

static int get_doomguy_face_row(int hp)
{
    if (hp <= 0)
        return (6);
    if (hp <= 30)
        return (5);
    if (hp <= 50)
        return (4);
    if (hp <= 70)
        return (3);
    if (hp <= 80)
        return (2);
    return (1);
}

static int get_doomguy_face_col(int hp)
{
    if (hp <= 0)
        return (0);
    if (hp <= 30)
        return (4);
    if (hp <= 50)
        return (3);
    if (hp <= 70)
        return (2);
    if (hp <= 80)
        return (1);
    return (0);
}

static void get_doomguy_face_indices(int hp, int armor, int *row, int *col)
{
    (void) armor;
    *row = get_doomguy_face_row(hp);
    *col = get_doomguy_face_col(hp);
}

void update_doom_guy_face(sfml_t *sfml)
{
    int hp = sfml->game->player->hp;
    int armor = sfml->game->player->armor;
    int row = 0;
    int col = 0;

    get_doomguy_face_indices(hp, armor, &row, &col);
    sfml->game->hud->doomguy_face_row = row;
    sfml->game->hud->doomguy_face_column = col;
    animate_doom_guy(sfml);
}

// static void get_doomguy_face(int hp, int armor, int *row, int *col)
// {
//     *row = 0;
//     *col = 0;
//     if (hp <= 0) {
//         *row = 5;
//         return;
//     }
//     if (hp < 30) {
//         *row = 2;
//         return;
//     }
//     if (hp < 70) {
//         *row = 1;
//         return;
//     }
//     if (armor > 0)
//         *row = 4;
// }
