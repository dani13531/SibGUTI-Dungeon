#pragma once

#include "map/map.h"

#define COLOR_BLUE "\x1b[34m"
#define COLOR_RED "\x1b[31m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_GREY "\x1b[90m"
#define COLOR_BLACK "\x1b[30m"

#define COLOR_BLUE_BG "\x1b[44m"
#define COLOR_RED_BG "\x1b[41m"
#define COLOR_YELLOW_BG "\x1b[43m"
#define COLOR_MAGENTA_BG "\x1b[45m"
#define COLOR_WHITE_BG "\x1b[47m"
#define COLOR_GREY_BG "\x1b[100m"
#define COLOR_BLACK_BG "\x1b[40m"

#define COLOR_RESET "\x1b[0m"
#define CLEAR_OUTPUT "\033[H\033[J"

typedef struct MapChar {
    char symbol;
    const char *color;
} MapChar;

#define PLAYER_CHAR (MapChar) {'@', COLOR_BLUE COLOR_WHITE_BG}
#define ENEMY_CHAR (MapChar) {'x', COLOR_RED COLOR_WHITE_BG}
#define WALL_CHAR (MapChar) {' ', COLOR_GREY_BG}
#define SPACE_CHAR (MapChar) {' ', COLOR_WHITE_BG}
#define CHEST_CHAR (MapChar) {'C', COLOR_BLACK COLOR_YELLOW_BG}
#define EXIT_CHAR (MapChar) {'E', COLOR_MAGENTA COLOR_WHITE_BG}

void clear_output(void);

void show_map(LevelMap *map);