#pragma once

#include "enemies/enemies.h"
#include "player/player.h"
#include "common/common.h"

typedef enum MessageFlag {
    MSG_COMMON = 0,
    MSG_UNCOMMON,
    MSG_WARNING
} MessageFlag;

enum map_flags {
    SPACE_FLAG = 0,      // 00
    WALL_FLAG = 1,       // 01
    FOG_FLAG = (1 << 1)  // 10
};

typedef struct LevelMapMessage {
    char text[256];
    MessageFlag flag;
} LevelMapMessage;

typedef struct Chest {
    Point position;
    int is_closed;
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

// 1 - если в клетке стена, 0 - если нету
int is_wall(int x, int y, LevelMap *map);

// 1 - если в клетке пусто (не стена), 0 - если нету
int is_space(int x, int y, LevelMap *map);

// 1 - если клетка покрыта туманом, 0 - если нет
int is_fog(int x, int y, LevelMap *map);

// Возвращает указатель на сундук (NULL - если закрытого сундука там нет)
Chest *is_having_closed_chest(int x, int y, LevelMap *map);

// Возвращает указатель на врага (NULL - если живого врага там нет)
Enemy *is_having_alive_enemy(int x, int y, LevelMap *map);

void generate_walls(int width, int height, int **map_matrix, int v_count, int h_count);

int generate_chests_arr(LevelMap *map);

int generate_enemies_arr(LevelMap *map);

// Очищает клетку карты с координатами [y][x] от тумана
// (x и y заранее проверять не нужно, если они за границами карты, функция не сломается)
void clear_from_fog(int x, int y, LevelMap *map);

void clear_from_fog_around(int x, int y, LevelMap *map);

void send_level_map_message(char *text, MessageFlag flag, LevelMap *map);

// Использовать так: if (generate_map(...) != 0) return 1; (ошибка выделения памяти)
int generate_map(LevelMap *map, int min_size, int floor, Player *player);

void free_map(LevelMap *map);
