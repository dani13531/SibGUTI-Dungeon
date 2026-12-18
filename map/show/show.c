#include "map/show/show.h"

#include <stdio.h>
#include "map/map.h"
#include "common/common.h"


void print_game_message(LevelMapMessage *message) {
    const char *color;
    switch (message->flag) {
        case MSG_COMMON:
            color = COLOR_WHITE;
            break;
        case MSG_UNCOMMON:
            color = COLOR_YELLOW;
            break;
        case MSG_WARNING:
            color = COLOR_RED;
            break;
    }

    printf("\n");
    print_colored_text(message->text, color);
    printf("\n");
}


void show_map(LevelMap *map) {
    MapChar matrix_to_show[map->height][map->width];

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (is_fog(x, y, map)) {
                matrix_to_show[y][x] = FOG_CHAR;
            } else if (is_wall(x, y, map)) {
                matrix_to_show[y][x] = WALL_CHAR;
            } else {
                matrix_to_show[y][x] = SPACE_CHAR;
            }
        }
    }
    
    if (!is_fog(map->exit.x, map->exit.y, map)) {
        matrix_to_show[map->exit.y][map->exit.x] = EXIT_CHAR;
    }
    
    if (map->chests != NULL) {
        for (int i = 0; i < map->chests_count; i++) {
            Point p = map->chests[i].position;
            if (is_having_closed_chest(p.x, p.y, map) && !is_fog(p.x, p.y, map)) {
                matrix_to_show[p.y][p.x] = CHEST_CHAR;
            }
        }
    }
    
    if (map->enemies != NULL) {
        for (int i = 0; i < map->enemies_count; i++) {
            Point p = map->enemies[i].position;
            if (is_having_alive_enemy(p.x, p.y, map) && !is_fog(p.x, p.y, map)) {
                matrix_to_show[p.y][p.x] = ENEMY_CHAR;
            }
        }
    }

    matrix_to_show[map->player.position.y][map->player.position.x] = PLAYER_CHAR;

    printf("\033[?2026h"); // Замораживаем экран!
    //set_cursor_home();
    clear_output();

    PlayerStats current_player_stats = get_real_stats(&map->player);

    printf("Этаж: %-3d | HP: %3d/%-3d | Монеты: %-4d | Врагов побеждено: %d/%d\n",
       map->floor,
       current_player_stats.hp,
       current_player_stats.max_hp,
       map->player.coins,
       map->player.current_floor_kills_count,
       map->kills_to_go_count
    );

    for (int i = 0; i < map->height; i++) {
        for (int j = 0; j < map->width; j++) {
            MapChar ch = matrix_to_show[i][j];
            printf("%s%c%s", ch.color, ch.symbol, COLOR_RESET);
        }

        printf("\n");
    }

    print_game_message(&map->message);

    printf("\033[?2026l"); // Размораживаем экран!
    fflush(stdout); // Мгновенно выводим весь готовый кадр одним куском!
}
