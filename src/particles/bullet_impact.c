/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** bullet_impact.c
*/

#include "wolf3d.h"

bullet_impact_t calculate_bullet_impact(sfml_t *sfml)
{
    bullet_impact_t impact = {0};
    player_t *player = sfml->game->player;
    float current_x = player->x;
    float current_y = player->y;
    float dx = cos(player->angle) * 1.0f;
    float dy = sin(player->angle) * 1.0f;

    while (is_within_bounds(current_x, current_y)) {
        if (is_wall(sfml, current_x, current_y)) {
            impact.hit_x = current_x - dx;
            impact.hit_y = current_y - dy;
            impact.distance = calculate_actual_distance(player->x, player->y,
                impact.hit_x, impact.hit_y);
            impact.hit_found = 1;
            break;
        }
        current_x += dx;
        current_y += dy;
    }
    return impact;
}

static float calculate_particle_size_from_distance(float distance)
{
    float base_size = 8.0f;
    float min_size = 2.0f;
    float max_size = 12.0f;
    float size = base_size * (200.0f / (distance + 50.0f));

    if (size < min_size)
        size = min_size;
    if (size > max_size)
        size = max_size;
    return size + (rand() % 3 - 1) * 0.5f;
}

void play_particle_at_impact(sfml_t *sfml, particle_t *particle,
    bullet_impact_t impact)
{
    if (!impact.hit_found || !particle || particle->life != 0)
        return;
    particle->life = 4;
    particle->size = calculate_particle_size_from_distance(impact.distance);
    particle->impact_x = impact.hit_x;
    particle->impact_y = impact.hit_y;
    sfSprite_setScale(particle->sheet->sprite, (sfVector2f)
        {particle->size, particle->size});
    if (particle->life > 0)
        update_particle_position(sfml, particle);
}

void update_particle_position(sfml_t *sfml, particle_t *particle)
{
    player_t *player = sfml->game->player;
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    float dx = particle->impact_x - player->x;
    float dy = particle->impact_y - player->y;
    float distance = sqrt(dx * dx + dy * dy);
    float impact_angle = atan2(dy, dx);
    float relative_angle = normalize_angle(impact_angle - player->angle);
    float distance_proj_plane = (window_size.y / 2) / tan(FOV / 2);

    particle->size = calculate_particle_size_from_distance(distance);
    sfSprite_setScale(particle->sheet->sprite, (sfVector2f)
        {particle->size, particle->size});
    sfSprite_setPosition(particle->sheet->sprite, (sfVector2f){
        window_size.x / 2 + tan(relative_angle) *
    distance_proj_plane + (rand() % 6 - 3) * particle->size * 0.2f,
        window_size.y / 2 + player->height_offset + (rand() % 6 - 3) *
        particle->size * 0.2f
    });
}
