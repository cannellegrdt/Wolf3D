/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** play_particle.c
*/

#include "wolf3d.h"

void play_particle(sfml_t *sfml, particle_t *particle)
{
    particle->life = 4;
    particle->size = 7 + rand() % 2 - 0.5f;
    sfSprite_setScale(particle->sheet->sprite, (sfVector2f)
        {particle->size, particle->size});
    sfSprite_setPosition(particle->sheet->sprite, (sfVector2f){
        get_centered_x(sfml, particle->sheet->sprite) + rand() % 10 - 2.0f,
        get_centered_y(sfml, particle->sheet->sprite) +
            (rand() % 4 - 1.0f) * particle->size
    });
}

void play_fire_particles(sfml_t *sfml, bullet_impact_t impact)
{
    weapon_t *weapon = sfml->game->player->weapon;
    int fire_count = 1;
    int count = 0;

    if (weapon->type == FIST)
        return;
    if (weapon->type == SHOTGUN)
        fire_count = 3;
    if (weapon->type == SUPER_SHOTGUN)
        fire_count = 5;
    for (int i = 0; i < NUM_PARTICLES && count < fire_count; i++) {
        if (sfml->game->dusts[i]->life == 0) {
            play_particle_at_impact(sfml, sfml->game->firesparks[i], impact);
            count++;
        }
    }
}

void play_dust_particles(sfml_t *sfml, bullet_impact_t impact)
{
    weapon_t *weapon = sfml->game->player->weapon;
    int dust_count = (weapon->type == SUPER_SHOTGUN) ? 3 : 1;
    int count = 0;

    for (int i = 0; i < NUM_PARTICLES && count < dust_count; i++) {
        if (sfml->game->dusts[i]->life == 0) {
            play_particle_at_impact(sfml, sfml->game->dusts[i], impact);
            count++;
        }
    }
}

void play_weapon_particle(sfml_t *sfml)
{
    bullet_impact_t impact = calculate_bullet_impact(sfml);

    if (!impact.hit_found)
        return;
    play_fire_particles(sfml, impact);
    play_dust_particles(sfml, impact);
}
