#pragma once

#include "common/common.h"

typedef struct Player Player;

// Сергей! Вот то что тут написано, оставь, оно нужно, от него отталкивайся:3
// имя врага - если надо, то храни его как-то по-другому

// get_random_enemy_stats(int floor) может тебе и не пригодится, но! короче сделай так, чтобы характеристики врага зависели от этажа
// этаж (floor) - то типа уровень в игре, чем больше floor, тем большге сложность
// вообще, этажей скорее всего в игре будет 5! учти

typedef struct EnemyStats {
    int damage;
    int hp;
    int max_hp;
    int defence;
    float crit_chance;
} EnemyStats;

typedef struct Enemy {
    const char *name;
    Point position;
    int is_alive;
    EnemyStats stats;
} Enemy;


EnemyStats get_random_enemy_stats(int floor);

Enemy generate_random_enemy(int floor);

int start_battle(Player *player, Enemy *enemy);