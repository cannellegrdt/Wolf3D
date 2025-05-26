/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw_enemies.c
*/

#include "wolf3d.h"

static void collect_visible_enemies(sfml_t *sfml,
    enemy_depth_t *visible_enemies, int *visible_count)
{
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (!sfml->game->enemies[i]->visible)
            continue;
        visible_enemies[*visible_count].enemy = sfml->game->enemies[i];
        visible_enemies[*visible_count].distance =
            sfml->game->enemies[i]->distance;
        (*visible_count)++;
    }
}

static void sort_enemies_by_distance(enemy_depth_t *visible_enemies,
    int visible_count, int i)
{
    enemy_depth_t temp;

    for (int j = 0; j < visible_count - i - 1; j++) {
        if (visible_enemies[j].distance < visible_enemies[j + 1].distance) {
            temp = visible_enemies[j];
            visible_enemies[j] = visible_enemies[j + 1];
            visible_enemies[j + 1] = temp;
        }
    }
}

static void draw_visible_enemies(sfml_t *sfml, enemy_depth_t *visible_enemies,
    int visible_count)
{
    for (int i = 0; i < visible_count; i++)
        sfRenderWindow_drawSprite(sfml->window,
            visible_enemies[i].enemy->current->sprite, NULL);
}

static void draw_enemy_with_clipping(sfml_t *sfml, enemy_t *enemy, 
    enemy_visibility_t visibility)
{
    sfSprite *sprite = enemy->current->sprite;
    sfIntRect original_rect;

    if (visibility.slice_count == 0 || !enemy->visible)
        return;
    original_rect = sfSprite_getTextureRect(sprite);
    if (visibility.slice_count == 4) {
        sfRenderWindow_drawSprite(sfml->window, sprite, NULL);
        return;
    }
    int sprite_width = original_rect.width;
    int slice_width = sprite_width / 4;
    sfIntRect clipped_rect = original_rect;
    clipped_rect.left += visibility.left_slice * slice_width;
    clipped_rect.width = visibility.slice_count * slice_width;
    sfSprite_setTextureRect(sprite, clipped_rect);
    sfVector2f pos = sfSprite_getPosition(sprite);
    sfVector2f scale = sfSprite_getScale(sprite);
    sfSprite_setPosition(sprite, (sfVector2f){pos.x + (visibility.left_slice *
        slice_width * scale.x), pos.y});
    sfRenderWindow_drawSprite(sfml->window, sprite, NULL);
    sfSprite_setTextureRect(sprite, original_rect);
    sfSprite_setPosition(sprite, pos);
}

void draw_enemies(sfml_t *sfml)
{
    enemy_depth_t visible_enemies[NUM_ENEMIES];
    int visible_count = 0;

    update_visibility_frame();
    
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemy_t *enemy = sfml->game->enemies[i];
        if (!enemy->visible)
            continue;
        
        enemy_visibility_t visibility = get_enemy_visibility(sfml, enemy, i);
        
        if (visibility.slice_count > 0) {
            visible_enemies[visible_count].enemy = enemy;
            visible_enemies[visible_count].distance = enemy->distance;
            visible_count++;
        }
    }
    for (int i = 0; i < visible_count - 1; i++) {
        for (int j = 0; j < visible_count - i - 1; j++) {
            if (visible_enemies[j].distance < visible_enemies[j + 1].distance) {
                enemy_depth_t temp = visible_enemies[j];
                visible_enemies[j] = visible_enemies[j + 1];
                visible_enemies[j + 1] = temp;
            }
        }
    }
    for (int i = 0; i < visible_count; i++) {
        enemy_t *enemy = visible_enemies[i].enemy;
        int enemy_id = 0;
        for (int j = 0; j < NUM_ENEMIES; j++) {
            if (sfml->game->enemies[j] == enemy) {
                enemy_id = j;
                break;
            }
        }
        enemy_visibility_t visibility = get_enemy_visibility(sfml, enemy, enemy_id);
        draw_enemy_with_clipping(sfml, enemy, visibility);
    }
}
