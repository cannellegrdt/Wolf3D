/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** options_utils.c
*/

#include "wolf3d.h"

void set_music_volume(sfml_t *sfml, int volume)
{
    if (sfml->music)
        sfMusic_setVolume(sfml->music, volume);
}

void set_sfx_volume(sfml_t *sfml, int volume)
{
    for (int i = 0; i < MAX_SOUND_BUFFER; i++) {
        if (sfml->sound->sound_player[i])
            sfSound_setVolume(sfml->sound->sound_player[i]->sound, volume);
    }
}

static void get_window_settings(sfml_t *sfml, sfVideoMode *mode,
    sfWindowStyle *style)
{
    if (sfml->menu->options->is_fullscreen) {
        mode->width = WINDOW_WIDTH;
        mode->height = WINDOW_HEIGHT;
        mode->bitsPerPixel = 32;
        *style = sfClose;
        sfml->menu->options->is_fullscreen = 0;
    } else {
        *mode = sfVideoMode_getDesktopMode();
        *style = sfFullscreen;
        sfml->menu->options->is_fullscreen = 1;
    }
}

void recreate_window(sfml_t *sfml, sfVideoMode mode, sfWindowStyle style)
{
    sfView *gameView = sfView_copy(sfml->game->cameras->camGame);
    sfView *hudView = sfView_copy(sfml->game->cameras->camHUD);
    sfView *menuView = sfView_copy(sfml->game->cameras->camMenu);

    sfRenderWindow_destroy(sfml->window);
    sfml->window = sfRenderWindow_create(mode, "Wolf3d", style, NULL);
    sfRenderWindow_setVerticalSyncEnabled(sfml->window, 1);
    sfRenderWindow_setView(sfml->window, menuView);
    sfml->game->cameras->camGame = gameView;
    sfml->game->cameras->camHUD = hudView;
    sfml->game->cameras->camMenu = menuView;
}

void toggle_fullscreen(sfml_t *sfml)
{
    sfVideoMode mode;
    sfWindowStyle style;

    get_window_settings(sfml, &mode, &style);
    recreate_window(sfml, mode, style);
}
