/*
** EPITECH PROJECT, 2024
** G-ING-210-LYN-2-1-wolf3d-evan.lafolie
** File description:
** procedural_map.c
*/

#include "wolf3d.h"

static region_t *create_region(void)
{
    region_t *region = salloc(sizeof(region_t));
    region->capacity = 100;
    region->size = 0;
    region->points = salloc(sizeof(point_t) * region->capacity);
    return region;
}

static void free_regions(region_t **regions, int region_count)
{
    for (int i = 0; i < region_count; i++) {
        if (regions[i]) {
            free(regions[i]->points);
            free(regions[i]);
        }
    }
    free(regions);
}

static void add_point_to_region(region_t *region, int x, int y)
{
    if (region->size >= region->capacity) {
        region->capacity *= 2;
        region->points = realloc(region->points, sizeof(point_t) *
        region->capacity);
    }
    region->points[region->size].x = x;
    region->points[region->size].y = y;
    region->size++;
}

static void generate_initial_noise(sfml_t *sfml)
{
    for (int y = 1; y < MAP_HEIGHT - 1; y++) {
        for (int x = 1; x < MAP_WIDTH - 1; x++)
            sfml->game->map[y][x] = (rand() % 100 < 45) ? 1 : 0;
    }
}

static int count_wall_neighbors(sfml_t *sfml, int x, int y, int radius)
{
    int count = 0;
    
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            count += ((x + dx) < 0 || (x + dx) >= MAP_WIDTH ||
                (y + dy) < 0 || (y + dy) >= MAP_HEIGHT) ? 1 :
                sfml->game->map[(y + dy)][(x + dx)];
        }
    }
    return count;
}

static void apply_cellular_automata_pass(sfml_t *sfml)
{
    int new_map[MAP_HEIGHT][MAP_WIDTH];

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                new_map[y][x] = 1;
            } else {
                int wall_count_1 = count_wall_neighbors(sfml, x, y, 1);
                int wall_count_2 = count_wall_neighbors(sfml, x, y, 2);
                
                if (wall_count_1 >= 5)
                    new_map[y][x] = 1;
                else if (wall_count_2 <= 2)
                    new_map[y][x] = 0;
                else
                    new_map[y][x] = sfml->game->map[y][x];
            }
        }
    }
    memcpy(sfml->game->map, new_map, sizeof(sfml->game->map));
}

static region_t *flood_fill_region(sfml_t *sfml, int start_x, int start_y,
    int visited[MAP_HEIGHT][MAP_WIDTH])
{
    if (visited[start_y][start_x] || sfml->game->map[start_y][start_x] == 1)
        return NULL;
    region_t *region = create_region();
    point_t *stack = salloc(sizeof(point_t) * MAP_WIDTH * MAP_HEIGHT);
    int stack_size = 0;

    stack[stack_size] = (point_t){start_x, start_y};
    stack_size++;
    while (stack_size > 0) {
        point_t current = stack[--stack_size];
        int x = current.x;
        int y = current.y;
        if (x < 1 || x >= MAP_WIDTH - 1 || y < 1 || y >= MAP_HEIGHT - 1 ||
            visited[y][x] || sfml->game->map[y][x] == 1) {
            continue;
        }
        visited[y][x] = 1;
        add_point_to_region(region, x, y);
        stack[stack_size] = (point_t){x + 1, y};
        stack_size++;
        stack[stack_size] = (point_t){x - 1, y};
        stack_size++;
        stack[stack_size] = (point_t){x, y + 1};
        stack_size++;
        stack[stack_size] = (point_t){x, y - 1};
        stack_size++;
    }
    free(stack);
    return region;
}

static region_t **find_all_regions(sfml_t *sfml, int *region_count)
{
    int visited[MAP_HEIGHT][MAP_WIDTH] = {0};
    region_t **regions = salloc(sizeof(region_t*) * 50);

    *region_count = 0;
    for (int y = 1; y < MAP_HEIGHT - 1; y++) {
        for (int x = 1; x < MAP_WIDTH - 1; x++) {
            if (!visited[y][x] && sfml->game->map[y][x] == 0) {
                region_t *region = flood_fill_region(sfml, x, y, visited);
                if (region && region->size > 5) {
                    regions[(*region_count)++] = region;
                } else if (region) {
                    free(region->points);
                    free(region);
                }
            }
        }
    }
    return regions;
}

static void create_tunnel(sfml_t *sfml, point_t from, point_t to)
{
    int x = from.x;
    int y = from.y;

    while (x != to.x || y != to.y) {
        sfml->game->map[y][x] = 0;
        if (rand() % 3 == 0) {
            if (x > 0)
                sfml->game->map[y][x-1] = 0;
            if (y > 0)
                sfml->game->map[y-1][x] = 0;
        }
        if (x < to.x)
            x++;
        else if (x > to.x)
            x--;
        if (y < to.y)
            y++;
        else if (y > to.y)
            y--;
    }
    sfml->game->map[to.y][to.x] = 0;
}

static void connect_regions(sfml_t *sfml, region_t **regions, int region_count)
{
    if (region_count < 2)
        return;
    for (int i = 0; i < region_count - 1; i++) {
        point_t from = regions[i]->points[rand() % regions[i]->size];
        point_t to = regions[i + 1]->points[rand() % regions[i + 1]->size];
        create_tunnel(sfml, from, to);
    }
    int extra_connections = region_count / 2 + rand() % 3;
    for (int i = 0; i < extra_connections; i++) {
        int r1 = rand() % region_count;
        int r2 = rand() % region_count;
        if (r1 != r2) {
            point_t from = regions[r1]->points[rand() % regions[r1]->size];
            point_t to = regions[r2]->points[rand() % regions[r2]->size];
            create_tunnel(sfml, from, to);
        }
    }
}

static void add_random_connections(sfml_t *sfml)
{
    int connections = 8 + rand() % 8;
    int x1;
    int y1;
    int x2;
    int y2;

    for (int i = 0; i < connections; i++) {
        x1 = 2 + rand() % (MAP_WIDTH - 4);
        y1 = 2 + rand() % (MAP_HEIGHT - 4);
        x2 = 2 + rand() % (MAP_WIDTH - 4);
        y2 = 2 + rand() % (MAP_HEIGHT - 4);
        if (sfml->game->map[y1][x1] == 0 && sfml->game->map[y2][x2] == 0)
            create_tunnel(sfml, (point_t){x1, y1}, (point_t){x2, y2});
    }
}

static void adjust_density(sfml_t *sfml)
{
    int wall_count = 0;
    int total_cells = (MAP_WIDTH - 2) * (MAP_HEIGHT - 2);

    for (int y = 1; y < MAP_HEIGHT - 1; y++) {
        for (int x = 1; x < MAP_WIDTH - 1; x++) {
            if (sfml->game->map[y][x] == 1)
                wall_count++;
        }
    }
    float current_ratio = (float)wall_count / total_cells;
    float target_ratio = 0.40f;

    if (current_ratio > target_ratio + 0.05f) {
        int to_remove = (current_ratio - target_ratio) * total_cells * 0.5f;
        for (int i = 0; i < to_remove; i++) {
            int x = 1 + rand() % (MAP_WIDTH - 2);
            int y = 1 + rand() % (MAP_HEIGHT - 2);
            if (sfml->game->map[y][x] == 1) {
                sfml->game->map[y][x] = 0;
            }
        }
    } else if (current_ratio < target_ratio - 0.05f) {
        int to_add = (target_ratio - current_ratio) * total_cells * 0.3f;
        for (int i = 0; i < to_add; i++) {
            int x = 1 + rand() % (MAP_WIDTH - 2);
            int y = 1 + rand() % (MAP_HEIGHT - 2);
            if (sfml->game->map[y][x] == 0) {
                int neighbors = count_wall_neighbors(sfml, x, y, 1);
                if (neighbors < 4)
                    sfml->game->map[y][x] = 1;
            }
        }
    }
}

static int how_many_exits(sfml_t *sfml, int x, int y)
{
    int exits = 0;

    if (sfml->game->map[y - 1][x] == 0)
        exits++;
    if (sfml->game->map[y + 1][x] == 0)
        exits++;
    if (sfml->game->map[y][x - 1] == 0)
        exits++;
    if (sfml->game->map[y][x + 1] == 0)
        exits++;
    return exits;
}

static void find_valid_spawn(sfml_t *sfml)
{
    int attempts = 0;
    int x;
    int y;

    while (attempts < 100) {
        x = 2 + rand() % (MAP_WIDTH - 4);
        y = 2 + rand() % (MAP_HEIGHT - 4);
        if (sfml->game->map[y][x] == 0 &&
            how_many_exits(sfml, x, y) >= 2) {
            sfml->game->player->x = x * TILE_SIZE + TILE_SIZE / 2;
            sfml->game->player->y = y * TILE_SIZE + TILE_SIZE / 2;
            return;
        }
        attempts++;
    }
    sfml->game->player->x = TILE_SIZE + TILE_SIZE / 2;
    sfml->game->player->y = TILE_SIZE + TILE_SIZE / 2;
    sfml->game->map[1][1] = 0;
}

void generate_procedural_map(sfml_t *sfml)
{
    int region_count;
    region_t **regions;

    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1)
                sfml->game->map[y][x] = 1;
        }
    }
    generate_initial_noise(sfml);
    for (int i = 0; i < 4; i++)
        apply_cellular_automata_pass(sfml);
    regions = find_all_regions(sfml, &region_count);
    if (region_count > 1)
        connect_regions(sfml, regions, region_count);
    add_random_connections(sfml);
    adjust_density(sfml);
    find_valid_spawn(sfml);
    free_regions(regions, region_count);
}
