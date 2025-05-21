/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** reset_particles.c
*/

#include "wolf3d.h"

void reset_particle(particle_t *particle)
{
    particle->life = 0;
    particle->size = 0.0f;
    particle->anim_timer = 0.0f;
    set_current_frame(particle->sheet, 0);
}
