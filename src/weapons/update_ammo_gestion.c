/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** update_ammo_gestion.c
*/

#include "wolf3d.h"

static int handle_pistol_ammo(player_t *player)
{
    if (player->ammo.normal > 0) {
        player->ammo.normal--;
        return (1);
    }
    return (0);
}

static int handle_shotgun_ammo(player_t *player)
{
    if (player->ammo.shotgun > 0) {
        player->ammo.shotgun--;
        return (1);
    }
    return (0);
}

static int handle_super_shotgun_ammo(player_t *player)
{
    if (player->ammo.super_shotgun > 0) {
        player->ammo.super_shotgun--;
        return (1);
    }
    return (0);
}

static int handle_chaingun_ammo(player_t *player)
{
    if (player->ammo.chaingun > 0) {
        player->ammo.chaingun--;
        return (1);
    }
    return (0);
}

int handle_ammo(player_t *player, weapon_t *weapon)
{
    switch (weapon->type) {
        case PISTOL:
        case SHOTGUN:
        case SUPER_SHOTGUN:
        case CHAINGUN:
            return handle_ammo_by_type(player, weapon->type);
        case FIST:
        default:
            return (1);
    }
}

int handle_ammo_by_type(player_t *player, int weapon_type)
{
    switch (weapon_type) {
        case PISTOL:
            return (handle_pistol_ammo(player));
        case SHOTGUN:
            return (handle_shotgun_ammo(player));
        case SUPER_SHOTGUN:
            return (handle_super_shotgun_ammo(player));
        case CHAINGUN:
            return (handle_chaingun_ammo(player));
        default:
            return (0);
    }
}
