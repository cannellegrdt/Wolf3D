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

void play_weapon_particle(sfml_t *sfml)
{
    particle_t *fire = NULL;
    particle_t *dust = NULL;

    for (int i = 0; i < NUM_PARTICLES; i++) {
        if (sfml->game->firesparks[i]->life == 0) {
            fire = sfml->game->firesparks[i];
            break;
        }
    }
    for (int i = 0; i < NUM_PARTICLES; i++) {
        if (sfml->game->dusts[i]->life == 0) {
            dust = sfml->game->dusts[i];
            break;
        }
    }
    if (sfml->game->player->weapon->type != FIST && fire)
        play_particle(sfml, fire);
    if (dust)
        play_particle(sfml, dust);
}
