/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** json_wirte.c
*/

#include "wolf3d.h"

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
    fprintf(file, "    \"ammo_normal\": %d,\n", player->ammo.normal);
    fprintf(file, "    \"ammo_shotgun\": %d,\n", player->ammo.shotgun);
    fprintf(file, "    \"ammo_super_shotgun\": %d,\n",
        player->ammo.super_shotgun);
    fprintf(file, "    \"ammo_chaingun\": %d,\n", player->ammo.chaingun);
    fprintf(file, "    \"bob_phase\": %.4f,\n", player->bob_phase);
    fprintf(file, "    \"height_offset\": %.2f\n", player->height_offset);
    fprintf(file, "  }");
}

static void json_write_detail_map(FILE *file, int map[MAP_HEIGHT][MAP_WIDTH],
    int x, int y)
{
    fprintf(file, "%d", map[y][x]);
    if (x < MAP_WIDTH - 1)
        fprintf(file, ",");
}

static void json_write_map(FILE *file, int map[MAP_HEIGHT][MAP_WIDTH])
{
    fprintf(file, "  \"map\": {\n");
    fprintf(file, "    \"width\": %d,\n", MAP_WIDTH);
    fprintf(file, "    \"height\": %d,\n", MAP_HEIGHT);
    fprintf(file, "    \"data\": [\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        fprintf(file, "      [");
        for (int x = 0; x < MAP_WIDTH; x++)
            json_write_detail_map(file, map, x, y);
        fprintf(file, "]");
        if (y < MAP_HEIGHT - 1)
            fprintf(file, ",");
        fprintf(file, "\n");
    }
    fprintf(file, "    ]\n");
    fprintf(file, "  }");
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
            weapons[i].sheet->anim_timer);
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

void write_json_to_file(FILE *file, save_data_t *save_data)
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
