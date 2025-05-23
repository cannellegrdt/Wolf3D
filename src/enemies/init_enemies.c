/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_enemies.c
*/

#include "wolf3d.h"

static void init_enemy_anims(enemy_t *enemy, char *enemy_name)
{
    char *walk_anim_name = my_strcat(enemy_name, "_walk");
    char *shoot_anim_name = my_strcat(enemy_name, "_shoot");
    char *death_anim_name = my_strcat(enemy_name, "_death");
    char *hurt_anim_name = my_strcat(enemy_name, "_hurt");

    enemy->walk = create_sprite_sheet(walk_anim_name, 55, 55, 4);
    enemy->shoot = create_sprite_sheet(shoot_anim_name, 55, 55, 2);
    enemy->death = create_sprite_sheet(death_anim_name, 55, 55, 5);
    enemy->hurt = create_sprite_sheet(hurt_anim_name, 55, 55, 1);
    enemy->current = enemy->walk;
    free(walk_anim_name);
    free(shoot_anim_name);
    free(death_anim_name);
    free(hurt_anim_name);
}

static char *get_enemy_type(void)
{
    int type = rand() % 3;

    if (type == 0)
        return "imp";
    if (type == 1)
        return "shotguy";
    return "soldier";
}

enemy_t *init_enemy(void)
{
    enemy_t *enemy = salloc(sizeof(enemy_t));
    char *enemy_name = "enemies/soldier";

    enemy->x = 0;
    enemy->y = 0;
    enemy->angle = 0;
    enemy->hp = 100;
    init_enemy_anims(enemy, enemy_name);
    return enemy;
}

void init_enemies(sfml_t *sfml)
{
    sfml->game->enemies = salloc(sizeof(enemy_t *) * NUM_ENEMIES);
    for (int i = 0; i < NUM_ENEMIES; i++)
        sfml->game->enemies[i] = init_enemy();
}
