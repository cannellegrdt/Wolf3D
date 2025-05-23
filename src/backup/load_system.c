/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** load_system.c
*/

#include "wolf3d.h"
#include <stdbool.h>

int compare_save_files(const void *a, const void *b)
{
    return strcmp(*(const char**)b, *(const char**)a);
}

char **list_save_files(int *count)
{
    DIR *dir;
    struct dirent *entry;
    char **saves = NULL;
    int capacity = 10;

    *count = 0;
    dir = opendir(SAVE_DIR);
    if (!dir) {
        printf("No save directory found.\n");
        return NULL;
    }
    saves = malloc(sizeof(char*) * capacity);
    if (!saves) {
        closedir(dir);
        return NULL;
    }
    while ((entry = readdir(dir)) != NULL) {
        if (strstr(entry->d_name, "save_") && strstr(entry->d_name, ".json")) {
            if (*count >= capacity) {
                capacity *= 2;
                saves = realloc(saves, sizeof(char *) * capacity);
            }
            saves[*count] = malloc(strlen(entry->d_name) + 1);
            strcpy(saves[*count], entry->d_name);
            (*count)++;
        }
    }
    closedir(dir);
    if (*count > 0)
        qsort(saves, *count, sizeof(char*), compare_save_files);
    return saves;
}

void free_save_list(char **saves, int count)
{
    if (!saves)
        return;
    for (int i = 0; i < count; i++)
        free(saves[i]);
    free(saves);
}

enum WEAPONS string_to_weapon_type(const char *str)
{
    if (!strcmp(str, "FIST"))
        return FIST;
    if (!strcmp(str, "PISTOL"))
        return PISTOL;
    if (!strcmp(str, "SHOTGUN"))
        return SHOTGUN;
    if (!strcmp(str, "SUPER_SHOTGUN"))
        return SUPER_SHOTGUN;
    if (!strcmp(str, "CHAINGUN"))
        return CHAINGUN;
    return PISTOL;
}

char *find_json_value(const char *json, const char *key)
{
    char search_pattern[MAX_FILENAME];
    char *pos;

    snprintf(search_pattern, sizeof(search_pattern), "\"%s\":", key);
    pos = strstr(json, search_pattern);
    if (!pos)
        return NULL;
    pos += strlen(search_pattern);
    while (*pos == ' ' || *pos == '\t' || *pos == '\n')
        pos++;
    return pos;
}

float parse_float_value(const char *json, const char *key)
{
    char *pos = find_json_value(json, key);

    if (!pos)
        return 0.0f;
    return atof(pos);
}

int parse_int_value(const char *json, const char *key)
{
    char *pos = find_json_value(json, key);

    if (!pos)
        return 0;
    return atoi(pos);
}

int parse_bool_value(const char *json, const char *key)
{
    char *pos = find_json_value(json, key);

    if (!pos)
        return 0;
    return (strncmp(pos, "true", 4) == 0) ? 1 : 0;
}

void parse_string_value(const char *json, const char *key, char *output,
    int max_len)
{
    char *pos = find_json_value(json, key);
    int i = 0;

    if (!pos)
        return;
    if (*pos == '"')
        pos++;
    while (i < max_len - 1 && pos[i] != '"' && pos[i] != '\0') {
        output[i] = pos[i];
        i++;
    }
    output[i] = '\0';
}

void parse_map_data(const char *json, int map[MAP_HEIGHT][MAP_WIDTH])
{
    char *data_start = strstr(json, "\"data\": [");
    int y = 0;
    int x = 0;
    char *pos;

    if (!data_start)
        return;
    data_start += strlen("\"data\": [");
    pos = data_start;
    while (*pos && y < MAP_HEIGHT) {
        if (*pos == '[') {
            pos++;
            x = 0;
            while (*pos && x < MAP_WIDTH && *pos != ']') {
                if (*pos >= '0' && *pos <= '9') {
                    map[y][x] = *pos - '0';
                    x++;
                }
                pos++;
            }
            y++;
        }
        pos++;
    }
}

static char *read_json_file(const char *filename)
{
    char full_path[MAX_FULLPATH];
    FILE *file;
    long file_size;
    char *json_content;

    snprintf(full_path, sizeof(full_path), "%s%s", SAVE_DIR, filename);
    file = fopen(full_path, "r");
    if (!file) {
        printf("Error: Could not open save file: %s\n", full_path);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    json_content = malloc(file_size + 1);
    if (!json_content) {
        fclose(file);
        return NULL;
    }
    fread(json_content, 1, file_size, file);
    json_content[file_size] = '\0';
    fclose(file);
    return json_content;
}

static void parse_player_data(const char *json_content, save_data_t *data)
{
    data->player.x = parse_float_value(json_content, "x");
    data->player.y = parse_float_value(json_content, "y");
    data->player.angle = parse_float_value(json_content, "angle");
    data->player.momentum_x = parse_float_value(json_content, "momentum");
    data->player.hp = parse_int_value(json_content, "health");
    data->player.armor = parse_int_value(json_content, "armor");
    data->player.ammo = parse_int_value(json_content, "ammo");
    data->player.bob_phase = parse_float_value(json_content, "bob_phase");
    data->player.height_offset = parse_float_value(json_content,
        "height_offset");
}

int parse_json_file(const char *filename, save_data_t *data)
{
    char *json_content;

    if (!filename || !data)
        return -1;
    json_content = read_json_file(filename);
    if (!json_content)
        return -1;
    parse_string_value(json_content, "version", data->version,
        sizeof(data->version));
    parse_string_value(json_content, "timestamp", data->timestamp,
        sizeof(data->timestamp));
    data->play_time = parse_float_value(json_content, "play_time");
    parse_player_data(json_content, data);
    parse_map_data(json_content, data->map);
    data->minimap_zoom = parse_float_value(json_content, "zoom_level");
    data->minimap_active = parse_bool_value(json_content, "is_active");
    free(json_content);
    printf("Successfully loaded save: %s\n", filename);
    return 0;
}

static void apply_player_data(sfml_t *sfml, save_data_t *data)
{
    if (!sfml->game->player)
        return;
    sfml->game->player->x = data->player.x;
    sfml->game->player->y = data->player.y;
    sfml->game->player->angle = data->player.angle;
    sfml->game->player->momentum_x = data->player.momentum_x;
    sfml->game->player->momentum_y = data->player.momentum_y;
    sfml->game->player->hp = data->player.hp;
    sfml->game->player->armor = data->player.armor;
    sfml->game->player->ammo = data->player.ammo;
    sfml->game->player->bob_phase = data->player.bob_phase;
    sfml->game->player->height_offset = data->player.height_offset;
    sfml->game->player->weapon_bob_x = 0.0f;
    sfml->game->player->weapon_bob_y = 0.0f;
}

static void apply_minimap_state(sfml_t *sfml, save_data_t *data)
{
    bool should_toggle = false;

    if (data->minimap_active && sfml->game->game_substate != MINI_MAP)
        should_toggle = true;
    else if (!data->minimap_active && sfml->game->game_substate == MINI_MAP)
        should_toggle = true;
    if (should_toggle)
        toggle_mini_map(sfml);
}

static void apply_minimap_zoom(sfml_t *sfml, save_data_t *data)
{
    float target_width;
    float target_height;

    if (!sfml->game->cameras || !sfml->game->cameras->camGame ||
        data->minimap_zoom <= 0)
        return;
    target_width = WINDOW_WIDTH * data->minimap_zoom;
    target_height = WINDOW_HEIGHT * data->minimap_zoom;
    sfView_setSize(sfml->game->cameras->camGame, (sfVector2f){target_width,
        target_height});
}

void apply_save_data(sfml_t *sfml, save_data_t *data)
{
    if (!sfml || !sfml->game || !data)
        return;
    apply_player_data(sfml, data);
    memcpy(sfml->game->map, data->map, sizeof(int) * MAP_HEIGHT * MAP_WIDTH);
    apply_minimap_state(sfml, data);
    apply_minimap_zoom(sfml, data);
    if (sfml->clocks)
        restart_clock(sfml);
    printf("Game state restored successfully!\n");
}

int load_game(sfml_t *sfml, const char *filename)
{
    save_data_t data = {0};

    if (parse_json_file(filename, &data) != 0)
        return -1;
    apply_save_data(sfml, &data);
    return 0;
}

int list_saves_and_load_latest(sfml_t *sfml)
{
    int count;
    char **saves = list_save_files(&count);
    int result;

    if (!saves || count == 0) {
        printf("No save files found.\n");
        return -1;
    }
    printf("Loading most recent save.\n");
    result = load_game(sfml, saves[0]);
    free_save_list(saves, count);
    if (result == 0)
        play_sound(sfml, "menu_select", 75);
    return result;
}
