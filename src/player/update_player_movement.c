/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_player_movement.c
*/

#include "wolf3d.h"

static void apply_forward_backward_momentum(sfml_t *sfml, float current_speed,
    float acceleration, int forward_key)
{
    player_t *player = sfml->game->player;

    if (forward_key == 1) {
        player->momentum_x += cos(player->angle) * current_speed *
            acceleration;
        player->momentum_y += sin(player->angle) * current_speed *
            acceleration;
    }
    if (forward_key == -1) {
        player->momentum_x -= cos(player->angle) * current_speed *
            acceleration;
        player->momentum_y -= sin(player->angle) * current_speed *
            acceleration;
    }
}

static void apply_strafe_momentum(sfml_t *sfml, float current_speed,
    float acceleration, int strafe_key)
{
    player_t *player = sfml->game->player;

    if (strafe_key == 1) {
        player->momentum_x += cos(player->angle + PI / 2) * current_speed *
            acceleration;
        player->momentum_y += sin(player->angle + PI / 2) * current_speed *
            acceleration;
    }
    if (strafe_key == -1) {
        player->momentum_x -= cos(player->angle + PI / 2) * current_speed *
            acceleration;
        player->momentum_y -= sin(player->angle + PI / 2) * current_speed *
            acceleration;
    }
}

static void apply_doom_strafe_bug(sfml_t *sfml, float acceleration,
    int forward_key, int strafe_key)
{
    player_t *player = sfml->game->player;
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(sfml->window);
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    int center_x = window_size.x / 2;
    int is_turning = (mouse_pos.x != center_x) ||
        sfKeyboard_isKeyPressed(sfKeyLeft) ||
        sfKeyboard_isKeyPressed(sfKeyRight);

    if (forward_key > 0 && strafe_key != 0 && is_turning) {
        player->momentum_x *= (1.0f + 0.4f * acceleration);
        player->momentum_y *= (1.0f + 0.4f * acceleration);
    }
}

static void limit_player_momentum(sfml_t *sfml, float is_sprinting,
    int forward_key, int strafe_key)
{
    player_t *player = sfml->game->player;
    float max_momentum = is_sprinting ? MAX_MOMENTUM * 1.4f : MAX_MOMENTUM;
    float momentum_magnitude = sqrtf(player->momentum_x * player->momentum_x +
        player->momentum_y * player->momentum_y);
    float scale;

    if (forward_key > 0 && strafe_key != 0)
        max_momentum *= 1.4f;
    if (momentum_magnitude > max_momentum) {
        scale = max_momentum / momentum_magnitude;
        player->momentum_x *= scale;
        player->momentum_y *= scale;
    }
}

void apply_player_movement(sfml_t *sfml, player_movement_t player_movement)
{
    if (sfKeyboard_isKeyPressed(sfKeyUp) || sfKeyboard_isKeyPressed(sfKeyZ)) {
        apply_forward_backward_momentum(sfml, player_movement.current_speed,
            player_movement.acceleration, 1);
        player_movement.forward_key = 1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyDown) || sfKeyboard_isKeyPressed(sfKeyS)){
        apply_forward_backward_momentum(sfml, player_movement.current_speed,
            player_movement.acceleration, -1);
        player_movement.forward_key = -1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        apply_strafe_momentum(sfml, player_movement.current_speed,
            player_movement.acceleration, -1);
        player_movement.strafe_key = -1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        apply_strafe_momentum(sfml, player_movement.current_speed,
            player_movement.acceleration, 1);
        player_movement.strafe_key = 1;
    }
}

void update_player_movement(sfml_t *sfml, float dt_factor)
{
    float current_speed = (sfKeyboard_isKeyPressed(sfKeyLShift) ||
        sfKeyboard_isKeyPressed(sfKeyRShift)) ? SPRINT_SPEED : MOVEMENT_SPEED;
    float acceleration = ACCELERATION * dt_factor;
    int is_sprinting = (current_speed == SPRINT_SPEED) ? 1 : 0;
    int forward_key = 0;
    int strafe_key = 0;

    apply_player_movement(sfml, (player_movement_t)
        {current_speed, acceleration, forward_key, strafe_key});
    apply_doom_strafe_bug(sfml, acceleration, forward_key, strafe_key);
    limit_player_momentum(sfml, is_sprinting, forward_key, strafe_key);
}
