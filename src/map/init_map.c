/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** init_map.c
*/

#include "wolf3d.h"

static void determine_map_borders(sfml_t *sfml, int i, int j)
{
    if (i == 0 || j == 0 || i == MAP_HEIGHT - 1 || j == MAP_WIDTH - 1)
        sfml->game->map[i][j] = 1;
    else
        determine_map_content(sfml, i, j, 0);
}

void determine_map_content(sfml_t *sfml, int i, int j, int check_player)
{
    int x = (int)floor(sfml->game->player->x / TILE_SIZE) * TILE_SIZE;
    int y = (int)floor(sfml->game->player->y / TILE_SIZE) * TILE_SIZE;

    if (check_player && ((i * TILE_SIZE) == x || (j * TILE_SIZE) == y)) {
        sfml->game->map[i][j] = 0;
    } else {
        if (rand() % 5 == 0)
            sfml->game->map[i][j] = 1;
        else
            sfml->game->map[i][j] = 0;
    }
}

static void init_map_default(sfml_t *sfml)
{
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++)
            determine_map_borders(sfml, i, j);
    }
    sfml->game->map[1][1] = 0;
}

static void fill_map_line(sfml_t *sfml, char *line, int i)
{
    char *token = strtok(line, " \n");
    int j = 1;

    while (token != NULL) {
        if (token[0] == '0' || token[0] == '1') {
            sfml->game->map[i][j] = token[0] - '0';
            j++;
        }
        token = strtok(NULL, " \n");
    }
}

static void determine_file_map(sfml_t *sfml, FILE *file)
{
    char *line = NULL;
    size_t len = 0;

    for (int i = 1; i < MAP_HEIGHT - 1; i++) {
        if (getline(&line, &len, file) == -1) {
            free(line);
            line = NULL;
            break;
        }
        fill_map_line(sfml, line, i);
        free(line);
        line = NULL;
    }
}

void init_map(sfml_t *sfml, FILE *file)
{
    if (file == NULL) {
        init_map_default(sfml);
        return;
    }
    determine_file_map(sfml, file);
    sfml->game->map[1][1] = 0;
}
