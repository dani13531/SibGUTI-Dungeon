#pragma once

#include "map/map.h"
#include "common/common.h"

typedef struct MapChar {
    char symbol;
    const char *color;
} MapChar;

#define PLAYER_CHAR (MapChar) {'@', COLOR_BLUE COLOR_WHITE_BG}
#define ENEMY_CHAR (MapChar) {'x', COLOR_RED COLOR_WHITE_BG}
#define WALL_CHAR (MapChar) {' ', COLOR_GREY_BG}
#define SPACE_CHAR (MapChar) {' ', COLOR_WHITE_BG}
#define FOG_CHAR (MapChar) {' ', COLOR_BLACK_BG}
#define CHEST_CHAR (MapChar) {'C', COLOR_BLACK COLOR_YELLOW_BG}
#define EXIT_CHAR (MapChar) {'E', COLOR_MAGENTA COLOR_WHITE_BG}

void clear_output(void);

void set_cursor_home(void);

void print_game_message(LevelMapMessage *message);

void show_map(LevelMap *map);