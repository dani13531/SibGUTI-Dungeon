#include "enemies/enemies.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/common.h"
#include "player/player.h"


Enemy generate_random_enemy(int floor) {
    if (floor < 1) floor = 1;
    if (floor > 5) floor = 5;

    int i = rand() % DEFINED_ENEMIES_COUNT;
    Enemy enemy = DEFINED_ENEMIES[i];

    enemy.stats.damage *= floor;
    enemy.stats.hp *= floor;
    enemy.stats.max_hp *= floor;
    enemy.stats.defence *= floor;
    enemy.stats.crit_chance *= floor;

    // чтобы крит не стал 250% на 5 этаже
    if (enemy.stats.crit_chance > 1.0f) enemy.stats.crit_chance = 1.0f;

    enemy.position.x = 0;
    enemy.position.y = 0;
    enemy.is_alive = 1;

    return enemy;
}
