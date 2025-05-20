/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_weapon.c
*/

#include "wolf3d.h"

static void handle_fist_anim(sfml_t *sfml, weapon_t *weapon)
{
    int new_current_frame = weapon->sheet->current_frame + 1;

    if (weapon->anim_timer >= FRAME_DURATION) {
        if (new_current_frame >= weapon->sheet->frames)
            new_current_frame = 1;
        set_current_frame(weapon->sheet, new_current_frame);
        if (new_current_frame == 2)
            play_sound(sfml, "fist_swing", 100);
        if (new_current_frame == 4)
            play_sound(sfml, "punch", 100);
        weapon->anim_timer -= FRAME_DURATION;
    }
}

static void handle_chaingun_anim(sfml_t *sfml, weapon_t *weapon)
{
    if (weapon->anim_timer >= FRAME_DURATION) {
        set_current_frame(weapon->sheet,
            weapon->sheet->current_frame == 1 ? 2 : 1);
        play_weapon_sound(sfml, sfml->game->player->weapon->type);
        weapon->anim_timer -= FRAME_DURATION;
    }
}

int handle_special_weapons(sfml_t *sfml, weapon_t *weapon)
{
    switch (weapon->type) {
        case CHAINGUN:
            handle_chaingun_anim(sfml, weapon);
            return 1;
        case FIST:
            handle_fist_anim(sfml, weapon);
            return 1;
        default:
            return 0;
    }
}

void update_weapon(sfml_t *sfml, weapon_t *weapon)
{
    if (!weapon->shooting) {
        set_current_frame(weapon->sheet, 0);
        weapon->anim_timer = 0.0f;
        return;
    }
    weapon->anim_timer += sfml->clocks->deltaTime;
    if (handle_special_weapons(sfml, weapon))
        return;
    if (weapon->anim_timer >= FRAME_DURATION) {
        set_current_frame(weapon->sheet, weapon->sheet->current_frame + 1);
        weapon->anim_timer -= FRAME_DURATION;
        if (weapon->sheet->current_frame == weapon->sheet->frames - 1)
            weapon->shooting = 0;
    }
}
