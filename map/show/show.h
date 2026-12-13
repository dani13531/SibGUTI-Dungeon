#pragma once

#include "map/map.h"

#define COLOR_BLUE "\x1b[34m"
#define COLOR_RED "\x1b[31m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_GREY "\x1b[90m"
#define COLOR_BLACK "\x1b[30m"

#define COLOR_RESET "\x1b[0m"
#define CLEAR_OUTPUT "\033[H\033[J"

typedef struct MapChar {
    char symbol;
    const char *color;
} MapChar;

#define PLAYER_CHAR (MapChar) {'@', COLOR_BLUE}
#define ENEMY_CHAR (MapChar) {'x', COLOR_RED}
#define WALL_CHAR (MapChar) {'#', COLOR_GREY}
#define SPACE_CHAR (MapChar) {' ', COLOR_BLACK}
#define CHEST_CHAR (MapChar) {'C', COLOR_YELLOW}
#define EXIT_CHAR (MapChar) {'E', COLOR_MAGENTA}

void clear_output(void);

void show_map(LevelMap *map);