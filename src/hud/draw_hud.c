/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** draw_hud.c
*/

#include "wolf3d.h"

static void draw_hud_text_value(sfml_t *sfml, sfText *text, sfVector2f pos)
{
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(sfml->window, text, NULL);
    sfText_destroy(text);
}

static void draw_hud_value(sfml_t *sfml, sfFont *font, int value,
    sfVector2f pos)
{
    char buffer[32];
    sfText *text_shadow;
    sfText *text;

    snprintf(buffer, sizeof(buffer), "%03d", value);
    text_shadow = sfText_create();
    sfText_setFont(text_shadow, font);
    sfText_setCharacterSize(text_shadow, 42);
    sfText_setString(text_shadow, buffer);
    sfText_setColor(text_shadow, sfColor_fromRGB(0, 0, 0));
    draw_hud_text_value(sfml, text_shadow, (sfVector2f){pos.x + 2, pos.y + 2});
    text = sfText_create();
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, 42);
    sfText_setString(text, buffer);
    sfText_setColor(text, sfColor_fromRGB(201, 201, 201));
    draw_hud_text_value(sfml, text, pos);
}

static void draw_hud_hp(sfml_t *sfml, sfFont *font, sfVector2u window_size)
{
    int hp;
    sfVector2f pos;

    hp = sfml->game->player->hp;
    pos.x = window_size.x / 2 - 160 - 315;
    pos.y = window_size.y - 80 - 40;
    draw_hud_value(sfml, font, hp, pos);
}

static void draw_hud_armor(sfml_t *sfml, sfFont *font, sfVector2u window_size)
{
    int armor;
    sfVector2f pos;

    armor = sfml->game->player->armor;
    pos.x = window_size.x / 2 + 120 + 50;
    pos.y = window_size.y - 80 - 40;
    draw_hud_value(sfml, font, armor, pos);
}

static int get_ammo_count(player_t *player)
{
    switch (player->weapon->type) {
        case PISTOL:
            return (player->ammo.normal);
        case SHOTGUN:
            return (player->ammo.shotgun);
        case SUPER_SHOTGUN:
            return (player->ammo.super_shotgun);
        case CHAINGUN:
            return (player->ammo.chaingun);
        default:
            return (0);
    }
}

static void draw_hud_ammo(sfml_t *sfml, sfFont *font, sfVector2u window_size)
{
    player_t *player = sfml->game->player;
    int ammo_count = get_ammo_count(player);
    sfVector2f pos;

    pos.x = window_size.x / 2 - 320 - 425;
    pos.y = window_size.y - 80 - 40;
    draw_hud_value(sfml, font, ammo_count, pos);
}

static void draw_hud_text(sfml_t *sfml)
{
    sfFont *font;
    sfVector2u window_size;

    font = sfml->fonts->doom_ui;
    window_size = sfRenderWindow_getSize(sfml->window);
    draw_hud_hp(sfml, font, window_size);
    draw_hud_armor(sfml, font, window_size);
    draw_hud_ammo(sfml, font, window_size);
}

void draw_hud(sfml_t *sfml)
{
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->stbar, NULL);
    update_doom_guy_face(sfml);
    sfRenderWindow_drawSprite(sfml->window, sfml->game->hud->doom_guy, NULL);
    draw_hud_text(sfml);
}
