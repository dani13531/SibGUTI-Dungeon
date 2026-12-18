<<<<<<< HEAD
#pragma once

#include "common/common.h"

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
=======
#pragma once

#include "common/common.h"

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
#define ENEMY_STATS_6 (EnemyStats){ .damage = 3, .hp = 1, .max_hp = 1, .defence = 0, .crit_chance = 0.1 }
#define ENEMY_STATS_7 (EnemyStats){ .damage = 6, .hp = 3, .max_hp = 3, .defence = 1, .crit_chance = 0.4 }
#define ENEMY_STATS_8 (EnemyStats){ .damage = 10, .hp = 8, .max_hp = 15, .defence = 10, .crit_chance = 0.8 }
#define ENEMY_STATS_9 (EnemyStats){ .damage = 20, .hp = 20, .max_hp = 20, .defence = 6, .crit_chance = 0.8 }
#define ENEMY_STATS_10 (EnemyStats){ .damage = 19, .hp = 19, .max_hp = 19, .defence = 5, .crit_chance = 0.8 }
#define ENEMY_STATS_11 (EnemyStats){ .damage = 10, .hp = 9, .max_hp = 12, .defence = 5, .crit_chance = 0.8 }
#define ENEMY_STATS_12 (EnemyStats){ .damage = 66, .hp = 66, .max_hp = 100, .defence = 30, .crit_chance = 1.0 }

#define ENEMY_GOBLIN (Enemy) { .name = "Гоблинс", .stats = ENEMY_STATS_1 }
#define ENEMY_MUHA (Enemy) { .name = "Злой Муха", .stats = ENEMY_STATS_2 }
#define ENEMY_GHNOME (Enemy) { .name = "Опасный гном", .stats = ENEMY_STATS_3 }
#define ENEMY_TARAKAN (Enemy) { .name = "Таракан", .stats = ENEMY_STATS_4 }
#define ENEMY_SLIME (Enemy) { .name = "Кровавый Слизень", .stats = ENEMY_STATS_5 }
#define ENEMY_BUG (Enemy) { .name = "Быстрый жук", .stats = ENEMY_STATS_6 }
#define ENEMY_WITCH (Enemy) { .name = "Ведьма", .stats = ENEMY_STATS_7 }
#define ENEMY_KNIGHT (Enemy) { .name = "Проклятый рыцарь", .stats = ENEMY_STATS_8 }
#define ENEMY_DEMON (Enemy) { .name = "Демон", .stats = ENEMY_STATS_9 }
#define ENEMY_ANGEL (Enemy) { .name = "Падший ангел", .stats = ENEMY_STATS_10 }
#define ENEMY_SCORPION (Enemy) { .name = "Скорпион", .stats = ENEMY_STATS_11 }
#define ENEMY_SOUL (Enemy) { .name = "Душа Пепла", .stats = ENEMY_STATS_12 }

#define DEFINED_ENEMIES_COUNT 12
#define DEFINED_ENEMIES (Enemy[]) { \
    ENEMY_GOBLIN, \
    ENEMY_MUHA, \
    ENEMY_GHNOME, \
    ENEMY_TARAKAN, \
    ENEMY_SLIME, \
    ENEMY_BUG, \
    ENEMY_WITCH, \
    ENEMY_KNIGHT, \
    ENEMY_DEMON, \
    ENEMY_ANGEL, \
    ENEMY_SCORPION, \
    ENEMY_SOUL \
}

Enemy generate_random_enemy(int floor);
>>>>>>> e2337230ec615ac8deada6d60d0a79d078221724
