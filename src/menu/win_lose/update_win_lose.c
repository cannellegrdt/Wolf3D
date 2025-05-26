/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** update_win_lose.c
*/

#include "wolf3d.h"

static void draw_statistics(sfml_t *sfml)
{
    char time_str[32];
    char stats_str[256];
    int minutes = (int)(sfml->win_lose->game_time / 60);
    int seconds = (int)(sfml->win_lose->game_time) % 60;
    
    snprintf(time_str, sizeof(time_str), "%02d:%02d", minutes, seconds);
    snprintf(stats_str, sizeof(stats_str), 
        "Game Time: %s\nEnemies Killed: %d\nRemaining HP: %d%%",
        time_str, sfml->win_lose->enemies_killed, sfml->win_lose->remaining_hp);
    
    sfText *stats_text = sfText_create();
    sfText_setFont(stats_text, sfml->fonts->doom_ui);
    sfText_setCharacterSize(stats_text, 32 * get_scale_factor(sfml));
    sfText_setString(stats_text, stats_str);
    sfText_setColor(stats_text, sfColor_fromRGB(200, 200, 200));
    
    sfVector2u window_size = sfRenderWindow_getSize(sfml->window);
    sfFloatRect text_bounds = sfText_getLocalBounds(stats_text);
    sfText_setPosition(stats_text, (sfVector2f){
        (window_size.x - text_bounds.width) / 2,
        window_size.y * 0.4f
    });
    
    sfText *shadow_text = sfText_copy(stats_text);
    sfText_setColor(shadow_text, sfColor_fromRGB(0, 0, 0));
    sfText_setPosition(shadow_text, (sfVector2f){
        sfText_getPosition(stats_text).x + 2,
        sfText_getPosition(stats_text).y + 2
    });
    
    sfRenderWindow_drawText(sfml->window, shadow_text, NULL);
    sfRenderWindow_drawText(sfml->window, stats_text, NULL);
    
    sfText_destroy(stats_text);
    sfText_destroy(shadow_text);
}

static void update_flash_phase(sfml_t *sfml)
{
    const float FLASH_DURATION = 0.3f;
    
    sfml->win_lose->flash_timer += sfml->clocks->deltaTime;
    
    if (sfml->win_lose->flash_timer >= FLASH_DURATION) {
        sfml->win_lose->transition_phase = 1;
        sfml->win_lose->fade_timer = 0.0f;
    }
}

static void update_fade_phase(sfml_t *sfml)
{
    const float FADE_DURATION = 1.0f;
    
    sfml->win_lose->fade_timer += sfml->clocks->deltaTime;
    
    float fade_progress = sfml->win_lose->fade_timer / FADE_DURATION;
    if (fade_progress > 1.0f) fade_progress = 1.0f;
    
    int alpha = (int)(fade_progress * 200);
    sfRectangleShape_setFillColor(sfml->win_lose->fade_overlay,
        sfColor_fromRGBA(0, 0, 0, alpha));
    if (sfml->win_lose->fade_timer >= FADE_DURATION)
        sfml->win_lose->transition_phase = 2;
}

static void draw_menu_phase(sfml_t *sfml)
{
    draw_game(sfml);
    sfRenderWindow_drawRectangleShape(sfml->window, sfml->win_lose->fade_overlay, NULL);
    sfRenderWindow_setView(sfml->window, sfml->game->cameras->camHUD);
    sfRenderWindow_drawSprite(sfml->window, sfml->win_lose->result_sprite, NULL);
    draw_statistics(sfml);
    sfRenderWindow_drawSprite(sfml->window, sfml->win_lose->restart_button->sprite, NULL);
    sfRenderWindow_drawSprite(sfml->window, sfml->win_lose->main_menu_button->sprite, NULL);
    sfRenderWindow_drawSprite(sfml->window, sfml->win_lose->exit_button->sprite, NULL);
}

void update_win_lose(sfml_t *sfml)
{
    if (!sfml->win_lose)
        return;
    switch (sfml->win_lose->transition_phase) {
        case 0:
            update_flash_phase(sfml);
            draw_game(sfml);
            float flash_intensity = sinf(sfml->win_lose->flash_timer * 15.0f) * 0.5f + 0.5f;
            sfRectangleShape_setFillColor(sfml->win_lose->flash_overlay,
                sfColor_fromRGBA(255, 0, 0, (int)(128 * flash_intensity)));
            sfRenderWindow_drawRectangleShape(sfml->window, sfml->win_lose->flash_overlay, NULL);
            break;
            
        case 1:
            update_fade_phase(sfml);
            draw_game(sfml);
            sfRenderWindow_drawRectangleShape(sfml->window, sfml->win_lose->fade_overlay, NULL);
            break;
        case 2:
            draw_menu_phase(sfml);
            break;
    }
}
