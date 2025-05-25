/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_weapon.c
*/

#include "wolf3d.h"

void update_weapon(sfml_t *sfml, weapon_t *weapon)
{
    if (!weapon->shooting) {
        set_current_frame(weapon->sheet, 0);
        weapon->sheet->anim_timer = 0.0f;
        return;
    }
    weapon->sheet->anim_timer += sfml->clocks->deltaTime;
    if (handle_special_weapons(sfml, weapon))
        return;
    if (weapon->sheet->anim_timer >= FRAME_DURATION) {
        set_current_frame(weapon->sheet, weapon->sheet->current_frame + 1);
        weapon->sheet->anim_timer -= FRAME_DURATION;
        if (weapon->sheet->current_frame == weapon->sheet->frames - 1)
            weapon->shooting = 0;
    }
}

static void make_particles_from_weapon(sfml_t *sfml, weapon_t *weapon)
{
    int i = 0;

    if (weapon->type == SHOTGUN) {
        for (; i < 7; i++)
            play_weapon_particle(sfml, i);
    }
    if (weapon->type == SUPER_SHOTGUN) {
        for (; i < 20; i++)
            play_weapon_particle(sfml, i);
    }
    play_weapon_particle(sfml, i);
}

void handle_weapon_anim(sfml_t *sfml, weapon_t *weapon)
{
    if (sfml->game->player->weapon->shooting ||
        sfml->game->player->weapon->sheet->current_frame != 0)
        return;
    sfml->game->player->weapon->shooting = 1;
    if (weapon->type != FIST)
        sfml->game->player->muzzle_flash_timer = MUZZLE_FLASH_DURATION;
    if ((sfml->game->player->weapon->type == CHAINGUN ||
        sfml->game->player->weapon->type == FIST)) {
        sfml->game->player->weapon->sheet->anim_timer = FRAME_DURATION;
        update_weapon(sfml, sfml->game->player->weapon);
    } else {
        make_particles_from_weapon(sfml, weapon);
        play_weapon_sound(sfml, weapon->type);
    }
}

static void play_particules(sfml_t *sfml, weapon_t *weapon)
{
    int max_val = 1;

    if (weapon->type == SHOTGUN)
        max_val = 7;
    else if (weapon->type == SUPER_SHOTGUN)
        max_val = 20;
    for (int i = 0; i < max_val; i++)
        play_weapon_particle(sfml, i);
}

static void handle_automatic_fire(sfml_t *sfml, weapon_t *weapon)
{
    float fire_rates[] = {[FIST] = 0.0f, [PISTOL] = 0.2f,
        [SHOTGUN] = 0.8f, [SUPER_SHOTGUN] = 1.2f, [CHAINGUN] = 0.1f};
    static float last_shot_time = 0.0f;
    float current_time = sfml->clocks->elapsed;

    if (weapon->type == FIST || weapon->type == CHAINGUN)
        return;
    if (current_time - last_shot_time >= fire_rates[weapon->type]) {
        if (handle_ammo(sfml->game->player, weapon)) {
            trigger_muzzle_flash(sfml);
            play_weapon_sound(sfml, weapon->type);
            play_particules(sfml, weapon);
            last_shot_time = current_time;
        }
    }
}

void handle_shooting(sfml_t *sfml, player_t *player)
{
    weapon_t *weapon = player->weapon;
    static int is_continuous_firing = 0;
    static float continuous_fire_timer = 0.0f;

    if (weapon->type == CHAINGUN || weapon->type == FIST) {
        if (!weapon->shooting && weapon->sheet->current_frame == 0 &&
            handle_ammo(player, weapon))
            handle_weapon_anim(sfml, weapon);
        return;
    }
    if (!weapon->shooting && weapon->sheet->current_frame == 0) {
        if (handle_ammo(player, weapon)) {
            handle_weapon_anim(sfml, weapon);
            is_continuous_firing = 1;
            continuous_fire_timer = 0.0f;
        }
    } else if (is_continuous_firing) {
        continuous_fire_timer += sfml->clocks->deltaTime;
        handle_automatic_fire(sfml, weapon);
    }
}

void handle_release_shooting(sfml_t *sfml, int *stop_firing_requested)
{
    static int is_continuous_firing = 0;

    if (sfml->game->player->weapon->shooting) {
        if (sfml->game->player->weapon->type == CHAINGUN)
            sfml->game->player->weapon->shooting = 0;
        if (sfml->game->player->weapon->type == FIST)
            *stop_firing_requested = 1;
    }
    is_continuous_firing = 0;
}
