#pragma once

#include "map/map.h"


enum input_chars {
    UP = 'w',
    LEFT = 'a',
    RIGHT = 'd',
    DOWN = 's',
    INTERACT = 'o',
    INVENTORY = 'i',
    HELP = 'h',
    EXIT_GAME = 'q'
};

typedef enum ActionResult {
    ACTION_NONE = 0,     // Игрок нажал не ту клавишу или упёрся в стену
    ACTION_MOVED,        // Обычный ход (после него ходят враги)
    ACTION_NEXT_FLOOR,   // Игрок дошёл до выхода!
    ACTION_EXIT_GAME     // Игрок нажал выход ()
} ActionResult;

ActionResult game_handle_input(LevelMap *map, char input_char);

int run_game(int size, int start_floor);
