#pragma once

#include "items/items.h"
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
    // Inventory inventory;
    Weapon current_weapon;
    Armor current_armor;
    unsigned int coins;
    int kills_count;
} Player;

// Возвращает реальные текущие характеристики игрока
PlayerStats get_real_stats(Player *player);