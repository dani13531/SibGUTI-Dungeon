#pragma once

#include "player/player.h"
#include "enemies/enemies.h"
#include <termios.h>

#define BATTLE_TICK_MS 100
#define ENEMY_HIT_TICKS 30
#define MAX_CODE_LEN 8

// Ввод без Enter: читаем одну букву сразу
typedef struct BattleInput {
    int active;
    struct termios old_t;
} BattleInput;

typedef struct BattleView {
    const char *enemy_name;
    const char *weapon_name;
    int enemy_hp;
    int enemy_max_hp;
    int player_hp;
    int player_max_hp;
    int shield;
    int shield_max;
    int dealt;
    int code_len;
    char code[MAX_CODE_LEN];
    int code_pos;
    int ticks_to_hit;
    int flash;
    int last_hit;
    int player_damage;
} BattleView;


// 1 - игрок победил, 0 - враг победил
int start_battle(Player *player, Enemy *enemy);