#pragma once

#include "enemies/enemies.h"
#include "player/player.h"
#include "common.h"

typedef enum MessageFlag {
    MSG_COMMON = 0,
    MSG_UNCOMMON,
    MSG_WARNING
} MessageFlag;

enum map_flags {
    SPACE_FLAG, //  0
    WALL_FLAG,  //  1
    FOG_FLAG    // 10
};

typedef struct LevelMapMessage {
    char text[128];
    MessageFlag flag;
} LevelMapMessage;

typedef struct Chest {
    Point position;
} Chest;

typedef struct LevelMap {
    int width;
    int height;
    int **map;
    int floor;
    Player player;
    Enemy *enemies; // указатель на первый элемент динамического массива, элементы которого - Enemy
    int enemies_count;
    Point spawn;
    Point exit;
    Chest *chests; // динамич. массив сундуков
    int chests_count;
    int kills_to_go_count;
    LevelMapMessage message;
} LevelMap;

Point generate_random_point(int width, int height);

int is_points_equal(Point *p1, Point *p2);

int is_empty_point(LevelMap *map, Point *point);

void generate_walls(int width, int height, int **map_matrix, int v_count, int h_count);

int generate_chests_arr(LevelMap *map);

int generate_enemies_arr(LevelMap *map);

// Очищает клетку карты с координатами [y][x] от тумана
clear_from_fog(int x, int y, LevelMap *map);

// Использовать так: if (generate_map(...) != 0) return 1; (ошибка выделения памяти)
int generate_map(LevelMap *map, int min_size, int floor, Player *player);

void free_map(LevelMap *map);
