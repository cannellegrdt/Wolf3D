/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** sound.c
*/

#include "wolf3d.h"

static sfSound *create_and_play_sound(sfSoundBuffer **buffer, const char *snd,
    int vol)
{
    sfSound *temp = sfSound_create();

    *buffer = sfSoundBuffer_createFromFile(sound(snd));
    if (!vol || vol < 0)
        vol = 100;
    if (!(*buffer) || !temp) {
        sfSoundBuffer_destroy(*buffer);
        return NULL;
    }
    sfSound_setBuffer(temp, *buffer);
    sfSound_setVolume(temp, vol);
    sfSound_play(temp);
    return temp;
}

void play_sound(sfml_t *sfml, const char *snd, int vol)
{
    sfSoundBuffer *buffer;
    sfSound *sound;
    sound_handler_t *sound_handler = sfml->sound;
    int active_sounds = sound_handler->active_sound_count;

    sound = create_and_play_sound(&buffer, snd, vol);
    if (!sound)
        return;
    if (active_sounds < MAX_SOUND_BUFFER) {
        if (sound_handler->sound_player[active_sounds] == NULL)
            sound_handler->sound_player[active_sounds]
                = salloc(sizeof(sound_player_t));
        sound_handler->sound_player[active_sounds]->sound = sound;
        sound_handler->sound_player[active_sounds]->buffer = buffer;
        sound_handler->active_sound_count++;
    }
}

void sound_update(sfml_t *sfml)
{
    sound_handler_t *sound_handler = sfml->sound;

    if (sound_handler->active_sound_count < 1)
        return;
    for (int i = 0; i < sound_handler->active_sound_count; i++) {
        if (sfSound_getStatus(sound_handler->sound_player[i]->sound)
            == sfPlaying)
            continue;
        sfSound_destroy(sound_handler->sound_player[i]->sound);
        sfSoundBuffer_destroy(sound_handler->sound_player[i]->buffer);
        free(sound_handler->sound_player[i]);
        for (int j = i; j < sound_handler->active_sound_count; j++)
            sound_handler->sound_player[j] =
                sound_handler->sound_player[j + 1];
        sound_handler->active_sound_count--;
        i--;
    }
}

void destroy_sounds(sfml_t *sfml)
{
    sound_handler_t *sound_handler = sfml->sound;

    if (sound_handler->active_sound_count < 1)
        return;
    for (int i = 0; i < sound_handler->active_sound_count; i++) {
        sfSound_destroy(sound_handler->sound_player[i]->sound);
        sfSoundBuffer_destroy(sound_handler->sound_player[i]->buffer);
        free(sound_handler->sound_player[i]);
    }
}

void init_sounds(sfml_t *sfml)
{
    sfml->sound = salloc(sizeof(sound_handler_t));
    sfml->sound->active_sound_count = 0;
    for (int i = 0; i < MAX_SOUND_BUFFER; i++)
        sfml->sound->sound_player[i] = NULL;
}

void free_sounds(sfml_t *sfml)
{
    destroy_sounds(sfml);
    free(sfml->sound);
    sfml->sound = NULL;
}
