/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** free_hud.c
*/

#include "wolf3d.h"

static void free_hud_sprites(hud_t *hud)
{
    if (hud->doom_guy) {
        sfSprite_destroy(hud->doom_guy);
        hud->doom_guy = NULL;
    }
    if (hud->stbar) {
        sfSprite_destroy(hud->stbar);
        hud->stbar = NULL;
    }
}

static void free_hud_textures(hud_t *hud)
{
    if (hud->doom_guy_texture) {
        sfTexture_destroy(hud->doom_guy_texture);
        hud->doom_guy_texture = NULL;
    }
    if (hud->stbar_texture) {
        sfTexture_destroy(hud->stbar_texture);
        hud->stbar_texture = NULL;
    }
    if (hud->doom_sprite_texture) {
        sfTexture_destroy(hud->doom_sprite_texture);
        hud->doom_sprite_texture = NULL;
    }
}

static void free_hud_clocks(hud_t *hud)
{
    if (hud->special_clock) {
        sfClock_destroy(hud->special_clock);
        hud->special_clock = NULL;
    }
    if (hud->doomguy_anim_clock) {
        sfClock_destroy(hud->doomguy_anim_clock);
        hud->doomguy_anim_clock = NULL;
    }
}

static void free_hud_fonts(fonts_t *fonts)
{
    if ((fonts) && (fonts->doom_ui)) {
        sfFont_destroy(fonts->doom_ui);
        fonts->doom_ui = NULL;
    }
}

void free_hud(sfml_t *sfml)
{
    if ((!sfml->game) || (!sfml->game->hud))
        return;
    free_hud_sprites(sfml->game->hud);
    free_hud_textures(sfml->game->hud);
    free_hud_clocks(sfml->game->hud);
    free_hud_fonts(sfml->fonts);
    free(sfml->game->hud);
    sfml->game->hud = NULL;
}
