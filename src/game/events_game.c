/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** events_game.c
*/

#include "wolf3d.h"

void handle_stop_firing_requested(sfml_t *sfml, int *stop_firing_requested)
{
    if ((*stop_firing_requested == 1)
        && (sfml->game->player->weapon->sheet->current_frame
            == sfml->game->player->weapon->sheet->frames - 1)) {
        sfml->game->player->weapon->shooting = 0;
        *stop_firing_requested = 0;
    }
}

int will_collide_with_wall(sfml_t *sfml, float new_x, float new_y)
{
    float padding = 20.0f;
    int map_x;
    int map_y;

    if ((new_x < padding)
        || ((new_x >= MAP_WIDTH * TILE_SIZE - (padding)) || (new_y < padding)
            || (new_y)) >= MAP_HEIGHT * TILE_SIZE - padding) {
        return (1);
    }
    map_x = (int) (new_x / TILE_SIZE);
    map_y = (int) (new_y / TILE_SIZE);
    if (sfml->game->map[map_y][map_x] != 0)
        return (1);
    return (0);
}

static int is_weapon_switch_allowed(sfml_t *sfml, int weapon_switch_requested)
{
    if (weapon_switch_requested == 0)
        return (0);
    if (!sfml->game->player->weapon->shooting)
        return (1);
    if ((sfml->game->player->weapon->type == CHAINGUN)
        || (sfml->game->player->weapon->type == FIST))
        return (1);
    return (0);
}

static sfFloatRect get_main_menu_rect(sfml_t *sfml)
{
    sfVector2u win_size;
    sfTexture *main_menu_tex;
    sfVector2u menu_size;
    sfFloatRect menu_rect = {0};

    win_size = sfRenderWindow_getSize(sfml->window);
    main_menu_tex = sfTexture_createFromFile(
        "assets/images/death/return_to_main_menu.png", NULL);
    if (!main_menu_tex)
        return (menu_rect);
    menu_size = sfTexture_getSize(main_menu_tex);
    menu_rect.left = (win_size.x - menu_size.x) / 2.0f;
    menu_rect.top = (win_size.y - menu_size.y) / 2.0f + 60;
    menu_rect.width = menu_size.x;
    menu_rect.height = menu_size.y;
    sfTexture_destroy(main_menu_tex);
    return (menu_rect);
}

static int is_mouse_on_main_menu(sfml_t *sfml)
{
    sfFloatRect menu_rect = get_main_menu_rect(sfml);
    sfVector2i mouse = sfMouse_getPositionRenderWindow(sfml->window);

    if ((menu_rect.width == 0) || (menu_rect.height == 0))
        return (0);
    return (sfFloatRect_contains(&menu_rect, mouse.x, mouse.y));
}

static void handle_game_end_events(sfml_t *sfml)
{
    if ((sfml->event.type == sfEvtMouseButtonPressed)
        && (sfml->event.mouseButton.button == sfMouseLeft)) {
        if (is_mouse_on_main_menu(sfml)) {
            switch_state(sfml,
                (switch_state_args_t){MENU, &update_menu, &events_menu});
        }
    }
}

void game_events(sfml_t *sfml)
{
    static int weapon_switch_requested = 0;

    handle_key_inputs(sfml, &weapon_switch_requested);
    handle_mouse_inputs(sfml, &weapon_switch_requested);
    if (sfJoystick_isConnected(CONTROLLER_ID))
        handle_controller_inputs(sfml, &weapon_switch_requested);
    if (is_weapon_switch_allowed(sfml, weapon_switch_requested)) {
        switch_weapon(sfml, weapon_switch_requested - 1);
        weapon_switch_requested = 0;
    }
    if ((sfml->game->game_substate == GAME_WIN)
        || (sfml->game->game_substate == GAME_LOSE)) {
        handle_game_end_events(sfml);
        return;
    }
}
