#pragma once

#include "items/items.h"
#include "inventory/inventory.h"
#include "common/common.h"


typedef struct PlayerStats {
    int damage;
    int hp;
    int max_hp;
    int defence;
    float crit_chance;
} PlayerStats;

typedef struct Player {
    Point position;
    PlayerStats stats;
    Inventory inventory;
    InventoryItem current_weapon;
    InventoryItem current_armor;
    unsigned int coins;
    int kills_count;
    int current_floor_kills_count;
} Player;

// Возвращает реальные текущие характеристики игрока
PlayerStats get_real_stats(Player *player);

void show_real_stats(Player *player);
