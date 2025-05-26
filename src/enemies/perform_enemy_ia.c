/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** perform_enemy_ia.c
*/

#include "wolf3d.h"

static enemy_ai_data_t ai_cache[NUM_ENEMIES];
static int current_frame = 0;

static float get_dir(int index)
{
    const float directions[8] = {
        0.0f,
        PI/4.0f,
        PI/2.0f,
        3*PI/4.0f,
        PI,
        5*PI/4.0f,
        3*PI/2.0f,
        7*PI/4.0f
    };

    return (float)directions[index];
}

static int is_position_free(sfml_t *sfml, float x, float y)
{
    return !will_collide_with_wall(sfml, x, y) && 
           !will_collide_with_enemy(sfml, x, y);
}

static float calculate_direction_to_player(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    float dx = player->x - enemy->world_x;
    float dy = player->y - enemy->world_y;

    return atan2f(dy, dx);
}

static int try_direct_movement(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    float target_angle = calculate_direction_to_player(sfml, enemy);
    float new_x = enemy->world_x + cosf(target_angle) * ENEMY_SPEED;
    float new_y = enemy->world_y + sinf(target_angle) * ENEMY_SPEED;

    if (is_position_free(sfml, new_x, new_y)) {
        enemy->world_x = new_x;
        enemy->world_y = new_y;
        enemy->x = enemy->world_x;
        enemy->y = enemy->world_y;
        ai_cache[enemy_id].state = AI_STATE_DIRECT;
        ai_cache[enemy_id].stuck_counter = 0;
        return 1;
    }
    return 0;
}

static void init_wall_following(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    float target_angle = calculate_direction_to_player(sfml, enemy);
    float left_angle = target_angle + PI/2.0f;
    float right_angle = target_angle - PI/2.0f;
    float left_x = enemy->world_x + cosf(left_angle) * ENEMY_SPEED;
    float left_y = enemy->world_y + sinf(left_angle) * ENEMY_SPEED;
    float right_x = enemy->world_x + cosf(right_angle) * ENEMY_SPEED;
    float right_y = enemy->world_y + sinf(right_angle) * ENEMY_SPEED;

    if (is_position_free(sfml, right_x, right_y)) {
        ai_cache[enemy_id].wall_follow_angle = right_angle;
        ai_cache[enemy_id].wall_follow_clockwise = 1;
    } else if (is_position_free(sfml, left_x, left_y)) {
        ai_cache[enemy_id].wall_follow_angle = left_angle;
        ai_cache[enemy_id].wall_follow_clockwise = 0;
    } else {
        ai_cache[enemy_id].wall_follow_angle = target_angle + PI;
        ai_cache[enemy_id].wall_follow_clockwise = 1;
    }
    ai_cache[enemy_id].state = AI_STATE_WALL_FOLLOW;
    ai_cache[enemy_id].stuck_counter = 0;
}

static int try_wall_following(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    enemy_ai_data_t *ai = &ai_cache[enemy_id];
    float angle = ai->wall_follow_angle;
    float new_x = enemy->world_x + cosf(angle) * ENEMY_SPEED;
    float new_y = enemy->world_y + sinf(angle) * ENEMY_SPEED;
    float turn_increment;

    if (is_position_free(sfml, new_x, new_y)) {
        enemy->world_x = new_x;
        enemy->world_y = new_y;
        enemy->x = enemy->world_x;
        enemy->y = enemy->world_y;
        turn_increment = ai->wall_follow_clockwise ? -PI/8.0f : PI/8.0f;
        ai->wall_follow_angle = normalize_angle(angle + turn_increment);
        if (ai->stuck_counter > 20) {
            if (try_direct_movement(sfml, enemy, enemy_id)) {
                ai->state = AI_STATE_DIRECT;
                return 1;
            }
        }
        ai->stuck_counter++;
        return 1;
    }
    turn_increment = ai->wall_follow_clockwise ? PI/4.0f : -PI/4.0f;
    ai->wall_follow_angle = normalize_angle(angle + turn_increment);
    ai->stuck_counter++;
    if (ai->stuck_counter > 100) {
        ai->state = AI_STATE_SEARCH;
        ai->stuck_counter = 0;
    }
    return 0;
}

static int try_search_movement(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    enemy_ai_data_t *ai = &ai_cache[enemy_id];

    for (int i = 0; i < 8; i++) {
        float new_x = enemy->world_x + cosf(get_dir((enemy_id + current_frame + i) % 8)) * ENEMY_SPEED;
        float new_y = enemy->world_y + sinf(get_dir((enemy_id + current_frame + i) % 8)) * ENEMY_SPEED;
        if (is_position_free(sfml, new_x, new_y)) {
            enemy->world_x = new_x;
            enemy->world_y = new_y;
            enemy->x = enemy->world_x;
            enemy->y = enemy->world_y;
            ai->state = AI_STATE_DIRECT;
            ai->stuck_counter = 0;
            return 1;
        }
    }
    ai->stuck_counter++;
    if (ai->stuck_counter > 50) {
        ai->state = AI_STATE_DIRECT;
        ai->stuck_counter = 0;
    }
    return 0;
}

void call_state_pathfinding(enemy_ai_data_t *ai, sfml_t *sfml, enemy_t *enemy,
    int enemy_id)
{
    switch (ai->state) {
        case AI_STATE_DIRECT:
            if (!try_direct_movement(sfml, enemy, enemy_id))
                init_wall_following(sfml, enemy, enemy_id);
            break;
        case AI_STATE_WALL_FOLLOW:
            try_wall_following(sfml, enemy, enemy_id);
            break;
        case AI_STATE_SEARCH:
            try_search_movement(sfml, enemy, enemy_id);
            break;
    }
}

void move_towards_player(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    player_t *player = sfml->game->player;
    enemy_ai_data_t *ai = &ai_cache[enemy_id];

    if ((current_frame + enemy_id) % 3 != 0)
        return;
    float dx = enemy->world_x - player->x;
    float dy = enemy->world_y - player->y;
    float distance = sqrtf(dx * dx + dy * dy);

    if (distance <= 25.0f)
        return;
    if (distance > 400.0f) {
        ai->state = AI_STATE_DIRECT;
        try_direct_movement(sfml, enemy, enemy_id);
        return;
    }
    call_state_pathfinding(ai, sfml, enemy, enemy_id);
    ai->update_frame = current_frame;
}

void init_enemy_pathfinding(void)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        ai_cache[i].state = AI_STATE_DIRECT;
        ai_cache[i].stuck_counter = 0;
        ai_cache[i].wall_follow_angle = 0.0f;
        ai_cache[i].wall_follow_clockwise = 1;
        ai_cache[i].update_frame = 0;
    }
    current_frame = 0;
}

void update_pathfinding_frame(void)
{
    current_frame++;
    if (current_frame > 10000)
        current_frame = 0;
}

static int enemy_can_see_player(sfml_t *sfml, enemy_t *enemy)
{
    player_t *player = sfml->game->player;
    float dx = player->x - enemy->world_x;
    float dy = player->y - enemy->world_y;
    float distance = sqrt(dx * dx + dy * dy);

    if (distance > 300.0f)
        return 0;
    return has_clear_line_of_sight(sfml, (line_t){enemy->world_x,
        enemy->world_y, player->x, player->y});
}

void perform_enemy_ia(sfml_t *sfml, enemy_t *enemy, int enemy_id)
{
    if (enemy->hp <= 0 || enemy->current == enemy->hurt)
        return;
    if (enemy->current == enemy->shoot) {
        handle_enemy_attack(sfml, enemy);
        return;
    }
    if (enemy_can_see_player(sfml, enemy)) {
        attack_player(sfml, enemy);
        if (enemy->current == enemy->walk)
            move_towards_player(sfml, enemy, enemy_id);
    }
}
