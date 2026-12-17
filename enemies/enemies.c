#include "enemies/enemies.h"
#include <stdlib.h>


Enemy generate_random_enemy(int floor) {
    int i = rand() % DEFINED_ENEMIES_COUNT;
    Enemy enemy = DEFINED_ENEMIES[i];
    enemy.stats.damage *= floor;
    enemy.stats.hp *= floor;
    enemy.stats.max_hp *= floor;
    enemy.stats.defence *= floor;
    enemy.stats.crit_chance *= floor;

    return enemy;
}