/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_camera_bop.c
*/

#include "wolf3d.h"

static float calculate_bob_speed(sfml_t *sfml)
{
    player_t *player = sfml->game->player;
    float momentum_magnitude = sqrtf(player->momentum_x * player->momentum_x +
        player->momentum_y * player->momentum_y);
    float speed_factor = momentum_magnitude / MAX_MOMENTUM;

    return BOB_SPEED * (1.0f + speed_factor);
}

static void update_bob_phase(sfml_t *sfml, float dt_factor)
{
    player_t *player = sfml->game->player;
    float bob_speed = calculate_bob_speed(sfml);

    player->bob_phase += bob_speed * dt_factor * 0.01f;
    if (player->bob_phase > PI * 2)
        player->bob_phase -= PI * 2;
}

static void calculate_bob_offset(sfml_t *sfml)
{
    player_t *player = sfml->game->player;
    float max_amplitude = player->bob_amplitude;
    float speed_factor = sqrtf(player->momentum_x * player->momentum_x +
        player->momentum_y * player->momentum_y) / MAX_MOMENTUM;

    player->bob_offset = sinf(player->bob_phase) * max_amplitude *
        speed_factor;
}

static void update_sideways_bob(sfml_t *sfml)
{
    player_t *player = sfml->game->player;
    float max_amplitude = player->bob_amplitude;
    float speed_factor = sqrtf(player->momentum_x * player->momentum_x +
        player->momentum_y * player->momentum_y) / MAX_MOMENTUM;
    float sideways_bob = cosf(player->bob_phase) * (max_amplitude * 0.5f)
        * speed_factor;

    if (player->momentum_x > 0)
        player->bob_offset += sideways_bob;
    if (player->momentum_x < 0)
        player->bob_offset -= sideways_bob;
}

void update_camera_bob(sfml_t *sfml, float dt_factor)
{
    player_t *player = sfml->game->player;
    float momentum_magnitude = sqrtf(player->momentum_x * player->momentum_x +
        player->momentum_y * player->momentum_y);

    if (momentum_magnitude > 0.1f) {
        player->is_moving = 1;
        update_bob_phase(sfml, dt_factor);
        calculate_bob_offset(sfml);
        update_sideways_bob(sfml);
    } else {
        player->is_moving = 0;
        if (fabsf(player->bob_offset) > 0.01f) {
            update_bob_phase(sfml, dt_factor);
            player->bob_offset *= 0.8f;
        } else
            player->bob_offset = 0.0f;
    }
}
