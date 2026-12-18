#include "game/game.h"

#include "map/map.h"
#include "player/player.h"
#include "items/items.h"
#include "inventory/inventory.h"
#include "enemies/enemies.h"
#include "map/show/show.h"
#include "messages/messages.h"
#include "common/common.h"
#include "battle/battle.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


void use_item(int item_i, Player *player) {
    InventoryItem *item = &(player->inventory.items[item_i]);
    switch (item->type) {
        case ITEM_WEAPON:
            InventoryItem tmp_weapon = player->current_weapon;
            player->current_weapon = *item;
            player->inventory.items[item_i] = tmp_weapon;

            break;
        case ITEM_ARMOR:
            InventoryItem tmp_armor = player->current_armor;
            player->current_armor = *item;
            player->inventory.items[item_i] = tmp_armor;

            break;
        case ITEM_HEAL_POTION:
            player->stats.hp = (player->stats.hp + item->hp_heal);

            if (player->stats.hp > player->stats.max_hp) {
                player->stats.hp = player->stats.max_hp;
            }

            player->inventory.items[item_i] = ITEM_NONE;
            break;

        case ITEM_NONETYPE:
        default:
            break;
    }
}

void do_inventory_menu(Player *player) {
    clear_output();
    show_inventory(&player->inventory);

    char ch = get_one_user_char("\n<Число - выбрать предмет; q - выход> ");

    // На самом деле, выход выход - любой символ, пхпхпх...
    if (ch == 'q') {
        return;

    // без явного unsigned из-за русских букв и др. может возникнуть неопр. поведение...
    } else if (isdigit((unsigned char)ch)) {
        int item_i = ch - '0';
        char message[256];
        snprintf(message, sizeof(message), "\n<Использовать (0) или выкинуть (1) предмет %s?> ", player->inventory.items[item_i].name);
        char item_action = get_one_user_char(message);
        switch (item_action) {
            case '0':
                use_item(item_i, player);
                break;

            case '1':
                player->inventory.items[item_i] = ITEM_NONE;
                break;
        }
    }
    fflush(stdout);
    clear_output();
}

void do_stats_menu(Player *player) {
    clear_output();
    show_real_stats(player);

    get_one_user_char("\n<q - выход> ");

    fflush(stdout);
    clear_output();
}

void do_upgrade_menu(Player *player) {
    while (1) {
        clear_output();

        char inv_header[128];
        snprintf(inv_header, sizeof(inv_header), "--- ПРОКАЧКА (Цена: %d монет | На счету: %u) ---\n\n", UPGRADE_COST, player->coins);
        print_colored_text(inv_header, COLOR_MAGENTA);
        printf("1. +1 Урон 🗡️\n");
        printf("2. +1%% Крит. шанс ✨\n");
        printf("3. +2 Макс. Хп ❤️\n");
        printf("4. +1 Защита 🛡️\n");

        char ch = get_one_user_char("\n<1-4 - улучшить; q - выход> ");

        if (ch == 'q') {
            break;
        }

        if (ch < '1' || ch > '4') {
            break;
        }

        if (player->coins < UPGRADE_COST) {
            print_colored_text("\nНедостаточно монет!\n", COLOR_RED);
            get_one_user_char("> ");
            continue;
        }

        switch (ch) {
            case '1':
                player->coins -= UPGRADE_COST;
                player->stats.damage += 1;
                break;
            case '2':
                if (player->stats.crit_chance < 1) {
                    player->coins -= UPGRADE_COST;
                    player->stats.crit_chance += 0.01;
                    if (player->stats.crit_chance > 1) {
                        player->stats.crit_chance = 1;
                    }
                }
                break;
            case '3':
                player->coins -= UPGRADE_COST;
                player->stats.max_hp += 2;
                player->stats.hp += 2;
                break;
            case '4':
                player->coins -= UPGRADE_COST;
                player->stats.defence += 1;
                break;
            default:
                break;
        }
    }
}


void open_chest(Chest *chest, LevelMap *map) {
    InventoryItem item = get_random_item();
    if (add_to_inventory(&item, &map->player.inventory) == 0) {
        chest->is_closed = 0;
        unsigned int coins = rand() % (MAX_COINS_FROM_CHEST + 1);
        map->player.coins += coins;

        char msg[sizeof(map->message.text)];
        snprintf(msg, sizeof(msg), "Сундук открыт! Найдено: %s и %u монет! (i - рюкзак)", item.name, coins);
        send_level_map_message(msg, MSG_UNCOMMON, map);
    }
}

ActionResult game_handle_input(LevelMap *map, char input_char) {
    int player_x_change = 0;
    int player_y_change = 0;

    switch (input_char) {
        case UP:
            if (map->player.position.y > 0) player_y_change = -1;
            break;
        case LEFT:
            if (map->player.position.x > 0) player_x_change = -1;
            break;
        case RIGHT:
            if (map->player.position.x < map->width - 1) player_x_change = 1;
            break;
        case DOWN:
            if (map->player.position.y < map->height - 1) player_y_change = 1;
            break;
        case EXIT_GAME:
            return ACTION_EXIT_GAME;

        case INVENTORY:
            do_inventory_menu(&map->player);
            return ACTION_NONE;

        case STATS:
            do_stats_menu(&map->player);
            return ACTION_NONE;

        case UPGRADE:
            do_upgrade_menu(&map->player);
            return ACTION_NONE;
    }

    if (player_x_change == 0 && player_y_change == 0) return ACTION_NONE;

    int new_player_x = map->player.position.x + player_x_change;
    int new_player_y = map->player.position.y + player_y_change;

        if (!is_wall(new_player_x, new_player_y, map)) {
        Chest *closed_chest_ptr = is_having_closed_chest(new_player_x, new_player_y, map);
        Enemy *alive_enemy_ptr = is_having_alive_enemy(new_player_x, new_player_y, map);

        if (map->exit.y == new_player_y && map->exit.x == new_player_x) {
            if (map->player.current_floor_kills_count < map->kills_to_go_count) {
                send_level_map_message("Недостаточно врагов побеждено!", MSG_WARNING, map);
                return ACTION_NONE;
            }

            return ACTION_NEXT_FLOOR;

        } else if (alive_enemy_ptr) {
            int win = start_battle(&map->player, alive_enemy_ptr);

            if (win) {
                char msg[256];
                map->player.kills_count++;
                map->player.current_floor_kills_count++;

                snprintf(msg, sizeof(msg), "Победа! %s повержен", alive_enemy_ptr->name);
                send_level_map_message(msg, MSG_UNCOMMON, map);

                // map->player.position.x = new_player_x;
                // map->player.position.y = new_player_y;
                // clear_from_fog_around(new_player_x, new_player_y, map);
                // return ACTION_MOVED;
                return ACTION_NONE;
            }

            send_level_map_message("Поражение... Игра окончена.", MSG_WARNING, map);
            return ACTION_EXIT_GAME;

        } else if (closed_chest_ptr) {
            open_chest(closed_chest_ptr, map);
            return ACTION_NONE;
        }

        map->player.position.x = new_player_x;
        map->player.position.y = new_player_y;

        // Рассеиваем туман перед персонажем!
        clear_from_fog_around(map->player.position.x, map->player.position.y, map);

        return ACTION_MOVED;
    }

    return ACTION_NONE;
}

int run_game(int size, int start_floor, int player_hp) {
    PlayerStats start_player_stats = {
        .damage = 0,
        .hp = player_hp,
        .max_hp = player_hp,
        .defence = 0,
        .crit_chance = 0
    };

    Player player = {
        .stats = start_player_stats,
        .inventory = get_empty_inventory(),
        .current_weapon = START_WEAPON,
        .current_armor = START_ARMOR,
        .coins = 0,
        .kills_count = 0,
        .current_floor_kills_count = 0
    };

    LevelMap level_map;
    if (generate_map(&level_map, size, start_floor, &player) != 0) return 1;

    int is_running = 1;
    char user_ch;

    clear_output();
    show_map(&level_map);
    user_ch = get_one_user_char("> ");

    while (is_running) {
        ActionResult res = game_handle_input(&level_map, user_ch);

        if (res == ACTION_NEXT_FLOOR) {
            clear_output();
            player = level_map.player;
            int next_floor = level_map.floor + 1;
            free_map(&level_map);

            if (generate_map(&level_map, size, next_floor, &player) != 0) return 1;

        } else if (res == ACTION_MOVED) {
            // двигаем врагов!
        } else if (res == ACTION_EXIT_GAME) {
            is_running = 0;
            break;
        }

        show_map(&level_map);
        user_ch = get_one_user_char("> ");
    }

    free_map(&level_map);
    return 0;
}
