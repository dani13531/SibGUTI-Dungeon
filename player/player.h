#pragma once

#include "items/items.h"
#include "common/common.h"

typedef struct Player {
    Point position;
    unsigned int hp;
    unsigned int max_hp;
    // Inventory inventory;
    Weapon current_weapon;
    Armor current_armor;
    unsigned int coins;
    int kills_count;
} Player;

// Возвращает реальное текущее хп игрока (с учётом брони)
int get_real_hp(Player *player);