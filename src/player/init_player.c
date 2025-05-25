/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_player.c
*/

#include "wolf3d.h"

void init_player(sfml_t *sfml)
{
    sfml->game->player = salloc(sizeof(player_t));
    sfml->game->player->x = TILE_SIZE + TILE_SIZE / 2;
    sfml->game->player->y = TILE_SIZE + TILE_SIZE / 2;
    sfml->game->player->angle = PI / 2;
    sfml->game->player->momentum_x = 0.0f;
    sfml->game->player->momentum_y = 0.0f;
    sfml->game->player->bob_phase = 0.0f;
    sfml->game->player->height_offset = 0.0f;
    sfml->game->player->weapon_bob_x = 0.0f;
    sfml->game->player->weapon_bob_y = 0.0f;
    sfml->game->player->hp = 100;
    sfml->game->player->armor = 0;
    sfml->game->player->armor = 0;
    sfml->game->player->ammo.normal = 50;
    sfml->game->player->ammo.shotgun = 8;
    sfml->game->player->ammo.super_shotgun = 4;
    sfml->game->player->ammo.chaingun = 100;
    sfml->game->player->weapon = NULL;
    sfml->game->player->flashlight_active = 0;
}
