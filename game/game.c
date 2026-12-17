#include "game/game.h"

#include "map/map.h"
#include "player/player.h"
#include "items/items.h"
#include "inventory/inventory.h"
#include "map/show/show.h"
#include "messages/messages.h"
#include "common/common.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void use_item(InventoryItem *item, Player *player) {
    switch (item->type) {
        case ITEM_WEAPON:
            player->current_weapon = *item;
            break;
        case ITEM_ARMOR:
            player->current_armor = *item;
            break;
        case ITEM_HEAL_POTION:
            player->stats.hp = (player->stats.hp + item->hp_heal);

            if (player->stats.hp > player->stats.max_hp) {
                player->stats.hp = player->stats.max_hp;
            }
            break;

        case ITEM_NONETYPE:
        default:
            break;
    }
}

void open_chest(Chest *chest, Player *player) {
    InventoryItem item = get_random_item();
    if (add_to_inventory(&item, &player->inventory) == 0) {
        chest->is_closed = 0;
        unsigned int coins = rand() % (MAX_COINS_FROM_CHEST + 1);
        player->coins += coins;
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
    }

    int new_player_x = map->player.position.x + player_x_change;
    int new_player_y = map->player.position.y + player_y_change;

    if (!is_wall(new_player_x, new_player_y, map)) {
        Chest *closed_chest_ptr = is_having_closed_chest(new_player_x, new_player_y, map);
        // Enemy *alive_enemy_ptr = is_having_alive_enemy(new_player_x, new_player_y, map);
    
        if (map->exit.y == new_player_y && map->exit.x == new_player_x) {
            return ACTION_NEXT_FLOOR;

        } else if (closed_chest_ptr) {
            open_chest(closed_chest_ptr, &map->player);
        }

        map->player.position.x = new_player_x;
        map->player.position.y = new_player_y;

        // Рассеиваем туман перед персонажем!
        clear_from_fog_around(map->player.position.x, map->player.position.y, map);

        return ACTION_MOVED;
    }

    return ACTION_NONE;
}

int run_game(int size, int start_floor) {
    PlayerStats start_player_stats = {
        .damage = 0,
        .hp = 5,
        .max_hp = 5,
        .defence = 0,
        .crit_chance = 0
    };

    Player player = {
        .stats = start_player_stats,
        .inventory = get_empty_inventory(),
        .current_weapon = START_WEAPON,
        .current_armor = START_ARMOR,
        .coins = 0,
        .kills_count = 0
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