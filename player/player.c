#include "player/player.h"
#include <stdio.h>

// Сергей! Эту функцию используй, она пока недоделанная, но будет работать правильно позже!
PlayerStats get_real_stats(Player *player) {
    PlayerStats stats = player->stats;
    stats.damage += player->current_weapon.damage;
    stats.hp += player->current_armor.hp_bonus;
    stats.max_hp += player->current_armor.hp_bonus;
    stats.defence += player->current_armor.defence;
    stats.crit_chance += player->current_weapon.crit_chance;

    return stats;
}

void show_real_stats(Player *player) {
    PlayerStats stats = get_real_stats(player);
    print_colored_text("--- ХАРАКТЕРИСТИКИ ---\n\n", COLOR_MAGENTA);
    printf(
        "Урон: %d 🗡️\nКрит. шанс: %d%%✨\nХп: %d/%d ❤️\nЗащита: %d 🛡️\n\n",
        stats.damage,
        (int)(stats.crit_chance * 100),
        stats.hp,
        stats.max_hp,
        stats.defence
    );
    print_colored_text("--- ЭКИПИРОВКА ---\n\n", COLOR_MAGENTA);

    char weapon_info[256];
    get_item_info(&player->current_weapon, weapon_info, sizeof(weapon_info));
    printf("%s\n\n", weapon_info);

    char armor_info[256];
    get_item_info(&player->current_armor, armor_info, sizeof(armor_info));
    printf("%s\n\n", armor_info);
}