#include "enemies/enemies.h"

// Про get_random_enemy_stats я уже писал, оставляй по своему усмеотрению, переделай короче как надо тебе
EnemyStats get_random_enemy_stats(int floor) {
    EnemyStats stats = {
        .damage = floor,
        .hp = floor,
        .max_hp = floor,
        .defence = floor,
        .crit_chance = ((float) floor) / 10.0
    };

    return stats;
}



// А вот эта функция нужна!!! Надо чтобы она возвращала врага, у которого характеристики зависят от этажа!
// position и is_alive можешь не трогать, они у меня и сами подставятся, а вот имя и характеристики - с тебя!
Enemy generate_random_enemy(int floor) {
    EnemyStats stats = get_random_enemy_stats(floor);
    Enemy enemy = {
        .name = "Враг",
        .stats = stats
    };

    return enemy;
}