#pragma once

#include "common/common.h"

typedef struct Player Player;

#define MAX_SIZEOF_NAME_ENEMY 64

typedef struct EnemyStats {
    int damage;
    int hp;
    int max_hp;
    int defence;
    float crit_chance;
} EnemyStats;

typedef struct Enemy {
    char name[MAX_SIZEOF_NAME_ENEMY];
    Point position;
    int is_alive;
    EnemyStats stats;
} Enemy;

#define ENEMY_STATS_1 (EnemyStats){ .damage = 5, .hp = 2, .max_hp = 2, .defence = 3, .crit_chance = 0.2 }
#define ENEMY_STATS_2 (EnemyStats){ .damage = 3, .hp = 3, .max_hp = 3, .defence = 1, .crit_chance = 0.1 }
#define ENEMY_STATS_3 (EnemyStats){ .damage = 1, .hp = 3, .max_hp = 3, .defence = 1, .crit_chance = 0.2 }
#define ENEMY_STATS_4 (EnemyStats){ .damage = 2, .hp = 2, .max_hp = 2, .defence = 1, .crit_chance = 0.3 }
#define ENEMY_STATS_5 (EnemyStats){ .damage = 4, .hp = 1, .max_hp = 1, .defence = 0, .crit_chance = 0.5 }

#define ENEMY_GOBLIN (Enemy) { .name = "Гоблинс", .stats = ENEMY_STATS_1 }
#define ENEMY_MUHA (Enemy) { .name = "Злой Муха", .stats = ENEMY_STATS_2 }
#define ENEMY_GHNOME (Enemy) { .name = "Опасный гном", .stats = ENEMY_STATS_3 }
#define ENEMY_TARAKAN (Enemy) { .name = "Таракан", .stats = ENEMY_STATS_4 }
#define ENEMY_SLIME (Enemy) { .name = "Кровавый Слизень", .stats = ENEMY_STATS_5 }

#define DEFINED_ENEMIES_COUNT 5
#define DEFINED_ENEMIES (Enemy[]) { \
    ENEMY_GOBLIN, \
    ENEMY_MUHA, \
    ENEMY_GHNOME, \
    ENEMY_TARAKAN, \
    ENEMY_SLIME \
}

Enemy generate_random_enemy(int floor);

// 1 - игрок победил, 0 - враг победил
int start_battle(Player *player, Enemy *enemy);
