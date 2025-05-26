/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** draw.c
*/

#include "wolf3d.h"

static void draw_end_textures(sfml_t *sfml, sfTexture *end_tex,
    sfTexture *main_menu_tex)
{
    sfSprite *end_sprite = sfSprite_create();
    sfSprite *main_menu_sprite = sfSprite_create();
    sfVector2u win_size = sfRenderWindow_getSize(sfml->window);
    sfVector2u end_size = sfTexture_getSize(end_tex);
    sfVector2u menu_size = sfTexture_getSize(main_menu_tex);

    sfSprite_setTexture(end_sprite, end_tex, sfTrue);
    sfSprite_setTexture(main_menu_sprite, main_menu_tex, sfTrue);
    sfSprite_setPosition(end_sprite,
        (sfVector2f){(win_size.x - end_size.x) / 2.0f,
            (win_size.y - end_size.y) / 2.0f - 60});
    sfSprite_setPosition(main_menu_sprite,
        (sfVector2f){(win_size.x - menu_size.x) / 2.0f,
            (win_size.y - end_size.y) / 2.0f + end_size.y});
    sfRenderWindow_drawSprite(sfml->window, end_sprite, NULL);
    sfRenderWindow_drawSprite(sfml->window, main_menu_sprite, NULL);
    sfSprite_destroy(end_sprite);
    sfSprite_destroy(main_menu_sprite);
}

void draw_end_screen(sfml_t *sfml, int win)
{
    sfTexture *main_menu_tex = NULL;
    sfTexture *end_tex = NULL;

    sfRenderWindow_clear(sfml->window, sfBlack);
    main_menu_tex = sfTexture_createFromFile(
        "assets/images/death/return_to_main_menu.png", NULL);
    end_tex =
        sfTexture_createFromFile(win ? "assets/images/death/you_win.png"
            : "assets/images/death/be_better.png", NULL);
    draw_end_textures(sfml, end_tex, main_menu_tex);
    sfRenderWindow_display(sfml->window);
    sfTexture_destroy(end_tex);
    sfTexture_destroy(main_menu_tex);
}

void draw_game(sfml_t *sfml)
{
    sfRenderWindow_setView(sfml->window, sfml->game->cameras->camGame);
    cast_all_rays(sfml);
    render_surfaces(sfml);
    render_sprites(sfml);
    draw_enemies(sfml);
    draw_particles(sfml);
    sfRenderWindow_setView(sfml->window, sfml->game->cameras->camHUD);
    draw_weapon(sfml);
    draw_hud(sfml);
}

void draw(sfml_t *sfml)
{
    switch (sfml->game->game_substate) {
        case NORMAL:
            draw_game(sfml);
            break;
        case MINI_MAP:
            sfRenderWindow_setView(sfml->window, sfml->game->cameras->camGame);
            render_mini_map(sfml);
            break;
        case GAME_WIN:
            draw_end_screen(sfml, 1);
            break;
        case GAME_LOSE:
            draw_end_screen(sfml, 0);
            break;
        default:
            break;
    }
    if (sfml->game->game_substate == NORMAL)
        update_weapon(sfml, sfml->game->player->weapon);
}
