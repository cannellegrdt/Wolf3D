/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** save_system.c
*/

#include "wolf3d.h"

static int create_save_directory(void)
{
    struct stat st = {0};

    if (stat(SAVE_DIR, &st) == -1)
        return MKDIR(SAVE_DIR);
    return 0;
}

static char *generate_save_filename(void)
{
    static char filename[MAX_FILENAME];
    time_t now;
    struct tm *timeinfo;

    time(&now);
    timeinfo = localtime(&now);
    snprintf(filename, MAX_FILENAME,
        "%ssave_%02d-%02d-%02d_%02d-%02d-%02d.json",
        SAVE_DIR, timeinfo->tm_year % 100,
        timeinfo->tm_mon + 1, timeinfo->tm_mday,
        timeinfo->tm_hour, timeinfo->tm_min,
        timeinfo->tm_sec
    );
    return filename;
}

static void set_save_metadata(save_data_t *data)
{
    time_t now = time(NULL);
    struct tm *timeinfo;

    strcpy(data->version, "1.0");
    timeinfo = localtime(&now);
    snprintf(data->timestamp, 32, "%02d-%02d-%02d_%02d-%02d-%02d",
        timeinfo->tm_year % 100, timeinfo->tm_mon + 1, timeinfo->tm_mday,
        timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

static void save_weapons_data(sfml_t *sfml, save_data_t *data)
{
    if (!sfml->game->weapons)
        return;
    for (int i = 0; i < WEAPONS_AMOUNT; i++) {
        if (sfml->game->weapons[i])
            memcpy(&data->weapons[i], sfml->game->weapons[i],
                sizeof(weapon_t));
    }
    data->current_weapon = (sfml->game->player && sfml->game->player->weapon) ?
        sfml->game->player->weapon->type : PISTOL;
}

static void save_camera_data(sfml_t *sfml, save_data_t *data)
{
    sfVector2f size;

    if (!sfml->game->cameras || !sfml->game->cameras->camGame)
        return;
    size = sfView_getSize(sfml->game->cameras->camGame);
    data->minimap_zoom = size.x / WINDOW_WIDTH;
    data->minimap_active = (sfml->game->game_substate == MINI_MAP) ? 1 : 0;
}

static void collect_save_data(sfml_t *sfml, save_data_t *data)
{
    if (!sfml || !sfml->game || !data)
        return;
    set_save_metadata(data);
    if (sfml->game->player)
        memcpy(&data->player, sfml->game->player, sizeof(player_t));
    memcpy(data->map, sfml->game->map, sizeof(int) * MAP_HEIGHT * MAP_WIDTH);
    save_weapons_data(sfml, data);
    save_camera_data(sfml, data);
    data->play_time = (sfml->clocks) ? sfml->clocks->elapsed : 0.0f;
}

static void json_write_player(FILE *file, player_t *player)
{
    fprintf(file, "  \"player\": {\n");
    fprintf(file, "    \"position\": {\"x\": %.2f, \"y\": %.2f},\n", player->x,
        player->y);
    fprintf(file, "    \"angle\": %.4f,\n", player->angle);
    fprintf(file, "    \"momentum\": {\"x\": %.4f, \"y\": %.4f},\n",
            player->momentum_x, player->momentum_y);
    fprintf(file, "    \"health\": %d,\n", player->hp);
    fprintf(file, "    \"armor\": %d,\n", player->armor);
    fprintf(file, "    \"ammo\": %d,\n", player->ammo);
    fprintf(file, "    \"bob_phase\": %.4f,\n", player->bob_phase);
    fprintf(file, "    \"height_offset\": %.2f\n", player->height_offset);
    fprintf(file, "  }");
}

static void json_write_map(FILE *file, int map[MAP_HEIGHT][MAP_WIDTH])
{
    fprintf(file, "  \"map\": {\n");
    fprintf(file, "    \"width\": %d,\n", MAP_WIDTH);
    fprintf(file, "    \"height\": %d,\n", MAP_HEIGHT);
    fprintf(file, "    \"data\": [\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        fprintf(file, "      [");
        for (int x = 0; x < MAP_WIDTH; x++) {
            fprintf(file, "%d", map[y][x]);
            if (x < MAP_WIDTH - 1)
                fprintf(file, ",");
        }
        fprintf(file, "]");
        if (y < MAP_HEIGHT - 1)
            fprintf(file, ",");
        fprintf(file, "\n");
    }
    fprintf(file, "    ]\n");
    fprintf(file, "  }");
}

static const char *weapon_type_to_string(enum WEAPONS type)
{
    switch (type) {
        case FIST:
            return "FIST";
        case PISTOL:
            return "PISTOL";
        case SHOTGUN:
            return "SHOTGUN";
        case SUPER_SHOTGUN:
            return "SUPER_SHOTGUN";
        case CHAINGUN:
            return "CHAINGUN";
        default:
            return "UNKNOWN";
    }
}

static void json_write_weapons(FILE *file, weapon_t weapons[WEAPONS_AMOUNT],
    int current)
{
    fprintf(file, "  \"weapons\": {\n");
    fprintf(file, "    \"current_weapon\": \"%s\",\n",
        weapon_type_to_string(current));
    fprintf(file, "    \"weapons_state\": [\n");
    for (int i = 0; i < WEAPONS_AMOUNT; i++) {
        fprintf(file, "      {\n");
        fprintf(file, "        \"type\": \"%s\",\n",
            weapon_type_to_string(weapons[i].type));
        fprintf(file, "        \"shooting\": %s,\n",
            weapons[i].shooting ? "true" : "false");
        fprintf(file, "        \"anim_timer\": %.4f\n",
            weapons[i].anim_timer);
        fprintf(file, "      }");
        if (i < WEAPONS_AMOUNT - 1)
            fprintf(file, ",");
        fprintf(file, "\n");
    }
    fprintf(file, "    ]\n");
    fprintf(file, "  }");
}

static void json_write_minimap(FILE *file, float zoom, int active)
{
    fprintf(file, "  \"minimap\": {\n");
    fprintf(file, "    \"zoom_level\": %.4f,\n", zoom);
    fprintf(file, "    \"is_active\": %s\n", active ? "true" : "false");
    fprintf(file, "  }");
}

static void json_write_stats(FILE *file, float play_time)
{
    fprintf(file, "  \"game_stats\": {\n");
    fprintf(file, "    \"play_time\": %.2f\n", play_time);
    fprintf(file, "  }");
}

static void write_json_to_file(FILE *file, save_data_t *save_data)
{
    fprintf(file, "{\n");
    fprintf(file, " \"version\": \"%s\",\n", save_data->version);
    fprintf(file, " \"timestamp\": \"%s\",\n", save_data->timestamp);
    json_write_player(file, &save_data->player);
    fprintf(file, ",\n");
    json_write_map(file, save_data->map);
    fprintf(file, ",\n");
    json_write_weapons(file, save_data->weapons, save_data->current_weapon);
    fprintf(file, ",\n");
    json_write_minimap(file, save_data->minimap_zoom,
        save_data->minimap_active);
    fprintf(file, ",\n");
    json_write_stats(file, save_data->play_time);
    fprintf(file, "\n");
    fprintf(file, "}\n");
}

int save_game(sfml_t *sfml)
{
    char *filename;
    save_data_t save_data = {0};
    FILE *file;

    if (!sfml || !sfml->game)
        return 84;
    if (create_save_directory() != 0)
        fprintf(stderr, "Warning: Could not create save directory\n");
    filename = generate_save_filename();
    collect_save_data(sfml, &save_data);
    file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Could not create save file: %s\n", filename);
        return 84;
    }
    write_json_to_file(file, &save_data);
    fclose(file);
    printf("Game saved successfully: %s\n", filename);
    return 0;
}
