#pragma once

#include "items/items.h"
#include "inventory/inventory.h"
#include "common/common.h"

typedef struct Player {
    Point position;
    unsigned int hp;
    unsigned int max_hp;
    Inventory inventory;
    InventoryItem current_weapon;
    InventoryItem current_armor;
    unsigned int coins;
    int kills_count;
} Player;

// Возвращает реальное текущее хп игрока (с учётом брони)
int get_real_hp(Player *player);