/*
** EPITECH PROJECT, 2025
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** update_sprites.c
*/

#include "wolf3d.h"

static void calculate_sprite_attributes(sprite_t *sprite, player_t *player)
{
    float dx = sprite->x - player->x;
    float dy = sprite->y - player->y;
    float half_fov = FOV / 2;

    sprite->distance = sqrtf(dx * dx + dy * dy);
    sprite->angle = atan2f(dy, dx) - player->angle;
    sprite->angle = normalize_angle(sprite->angle);
    sprite->is_visible = (sprite->angle > - half_fov && sprite->angle <
        half_fov);
}

void update_sprites(sfml_t *sfml)
{
    sprites_manager_t *manager = sfml->game->sprites;
    player_t *player = sfml->game->player;

    for (int i = 0; i < manager->count; i++)
        calculate_sprite_attributes(&manager->sprites[i], player);
}

void update_skull(sfml_t *sfml, sprite_sheet_t *sheet)
{
    static float anim_timer = 0.0f;
    static const float anim_delay = GAME_TIC * 24;

    anim_timer += sfml->clocks->deltaTime;
    if (anim_timer >= anim_delay) {
        set_current_frame(sheet, sheet->current_frame == 1 ? 0 : 1);
        anim_timer -= anim_delay;
    }
}
