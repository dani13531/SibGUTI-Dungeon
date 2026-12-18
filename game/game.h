#pragma once

#include "map/map.h"
#include "items/items.h"

#define START_WEAPON (InventoryItem) { .name = "Кулак", .type = ITEM_WEAPON, .damage = 1, .crit_chance = 0.0}
#define START_ARMOR (InventoryItem) { .name = "Лёгкое ничего", .type = ITEM_ARMOR, .hp_bonus = 0, .defence = 0}

#define MAX_COINS_FROM_CHEST 30
#define UPGRADE_COST 5

enum input_chars {
    UP = 'w',
    LEFT = 'a',
    RIGHT = 'd',
    DOWN = 's',
    INTERACT = 'o',
    INVENTORY = 'i',
    STATS = 'p',
    UPGRADE = 'u',
    HELP = 'h',
    EXIT_GAME = 'q'
};

typedef enum ActionResult {
    ACTION_NONE = 0,     // Игрок нажал не ту клавишу или упёрся в стену
    ACTION_MOVED,        // Обычный ход (после него ходят враги)
    ACTION_NEXT_FLOOR,   // Игрок дошёл до выхода!
    ACTION_EXIT_GAME     // Игрок выбрал выход из игры
} ActionResult;

void use_item(int item_i, Player *player);

void do_inventory_menu(Player *player);

void do_stats_menu(Player *player);

void do_upgrade_menu(Player *player);

void open_chest(Chest *chest, LevelMap *map);

ActionResult game_handle_input(LevelMap *map, char input_char);

int run_game(int size, int start_floor, int player_hp);
