#include "map/map.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map/matrix/matrix.h"
#include "enemies/enemies.h"
#include "messages/messages.h"
#include "player/player.h"
#include "common/common.h"

Point generate_random_point(int width, int height) {
    Point point = {
        .x = rand() % width,
        .y = rand() % height
    };

    return point;
}

int is_points_equal(Point *p1, Point *p2) {
    return p1->x == p2->x && p1->y == p2->y;
}

int is_empty_point(LevelMap *map, Point *point) {
    if (
        point->x < 0 || point->x >= map->width ||
        point->y < 0 || point->y >= map->height
    ) return 0;

    if (
        is_wall(point->x, point->y, map) ||
        is_points_equal(&map->player.position, point) ||
        is_points_equal(&map->exit, point) ||
        is_points_equal(&map->spawn, point)
    ) return 0;

    if (is_having_alive_enemy(point->x, point->y, map)) return 0;

    if (is_having_closed_chest(point->x, point->y, map)) return 0;

    return 1;
}

int is_wall(int x, int y, LevelMap *map) {
    if ((map->map[y][x] & 1) == WALL_FLAG) {
        return 1;
    }
    return 0;
}

int is_space(int x, int y, LevelMap *map) {
    if ((map->map[y][x] & 1) == SPACE_FLAG) {
        return 1;
    }
    return 0;
}

int is_fog(int x, int y, LevelMap *map) {
    if ((map->map[y][x] & FOG_FLAG) == FOG_FLAG) {
        return 1;
    }
    return 0;
}

Chest *is_having_closed_chest(int x, int y, LevelMap *map) {
    if (map->chests != NULL) {
        for (int i = 0; i < map->chests_count; i++) {
            Chest chest = map->chests[i];
            if (chest.is_closed && is_points_equal(&chest.position, &(Point){ .x = x, .y = y })) {
                return &map->chests[i];
            }
        }
    }

    return NULL;
}


Enemy *is_having_alive_enemy(int x, int y, LevelMap *map) {
    if (map->enemies != NULL) {
        for (int i = 0; i < map->enemies_count; i++) {
            Enemy enemy = map->enemies[i];
            if (enemy.is_alive && is_points_equal(&enemy.position, &(Point){ .x = x, .y = y })) {
                return &map->enemies[i];
            }
        }
    }

    return NULL;
}

void generate_walls(int width, int height, int **map_matrix, int v_count, int h_count) {
    
    // Внешние стены - на границах карты
    for (int x = 0; x < width; x++) {
        map_matrix[0][x] = WALL_FLAG;
        map_matrix[height - 1][x] = WALL_FLAG;
    }
    for (int y = 0; y < height; y++) {
        map_matrix[y][0] = WALL_FLAG;
        map_matrix[y][width - 1] = WALL_FLAG;
    }

    // Внутренние стены - если карта не слишком маленькая
    if (width < 5 || height < 5) return;

    // Вертикальные стены
    int v_interval;
    if (v_count > 0) {
        v_interval = (width - 2) / (v_count + 1);
        // Ставим, только если между стенами есть хотя бы 1 клетка прохода
        if (v_interval >= 2) {
            for (int i = 0; i < v_count; i++) {
                int x = v_interval * (i + 1);
                for (int y = 1; y < height - 1; y++) {
                    map_matrix[y][x] = WALL_FLAG;
                }
            }
        }
    }

    // Горизонтальные стены
    int h_interval;
    if (h_count > 0) {
        h_interval = (height - 2) / (h_count + 1);
        if (h_interval >= 2) {
            for (int i = 0; i < h_count; i++) {
                int y = h_interval * (i + 1);
                for (int x = 1; x < width - 1; x++) {
                    map_matrix[y][x] = WALL_FLAG;
                }
            }
        }
    }

    // Пробиваем двери
    if (v_count > 0 && v_interval >= 2) {
        int prev_x = 1;
        for (int i = 0; i <= v_count; i++) {
            int x = (i < v_count) ? v_interval * (i + 1) : (width - 1);
            if (x > prev_x && h_count > 0 && h_interval >= 2) {
                for (int j = 0; j < h_count; j++) {
                    int y = h_interval * (j + 1);
                    int door_x = prev_x + (rand() % (x - prev_x));
                    map_matrix[y][door_x] = SPACE_FLAG;
                }
            }
            prev_x = x + 1;      
        }
    }

    if (h_count > 0 && h_interval >= 2) {
        int prev_y = 1;
        for (int i = 0; i <= h_count; i++) {
            int y = (i < h_count) ? h_interval * (i + 1) : (height - 1);
            if (y > prev_y && v_count > 0 && v_interval >= 2) {
                for (int j = 0; j < v_count; j++) {
                    int x = v_interval * (j + 1);
                    int door_y = prev_y + (rand() % (y - prev_y));
                    map_matrix[door_y][x] = SPACE_FLAG;
                }
            }
            prev_y = y + 1;      
        }
    }
}

int generate_chests_arr(LevelMap *map) {
    int chests_count = map->chests_count;

    if (chests_count <= 0) {
        map->chests = NULL;
        return 1;
    }

    /*
    При использовании calloc там будут лежать нули!
    то есть изначально все сундуки будут находиться в позиции (0, 0), а там стены!
    -> из-за этого всё будет ок!
    */
    map->chests = calloc(chests_count, sizeof(Chest));
    if (map->chests == NULL) return 1;

    for (int i = 0; i < chests_count; i++) {
        Point position = generate_random_point(map->width, map->height);
        while (!is_empty_point(map, &position)) {
            position = generate_random_point(map->width, map->height);
        }

        // Компилятор уже знает, что map->chests - это указатель на Chest
        map->chests[i].position = position; 
        map->chests[i].is_closed = 1;
    }

    return 0;
}

int generate_enemies_arr(LevelMap *map) {
    int enemies_count = map->enemies_count;

    if (enemies_count <= 0) {
        map->enemies = NULL;
        return 1;
    }

    /*
    При использовании calloc там будут лежать нули!
    то есть изначально все враги будут находиться в позиции (0, 0), а там стены!
    -> из-за этого всё будет ок!
    */
    map->enemies = calloc(enemies_count, sizeof(Enemy));
    if (map->enemies == NULL) return 1;

    for (int i = 0; i < enemies_count; i++) {
        Point position = generate_random_point(map->width, map->height);
        while (!is_empty_point(map, &position)) {
            position = generate_random_point(map->width, map->height);
        }

        Enemy enemy = generate_random_enemy(map->floor);
        enemy.position = position;
        enemy.is_alive = 1;

        map->enemies[i] = enemy;

        /*
        // Компилятор уже знает, что map->enemies - это указатель на Enemy
        map->enemies[i].position = position; 
        map->enemies[i].is_alive = 1;
        */
    }

    return 0;
}

void clear_from_fog(int x, int y, LevelMap *map) {
    if (x >= 0 && x < map->width && y >= 0 && y < map->height) {
        map->map[y][x] &= 1; // 0b01 - то есть оставляем лишь правый битик с типом клетки (стена/пусто) 
    }
}

void clear_from_fog_around(int x, int y, LevelMap *map) {
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            clear_from_fog(
                x + dx,
                y + dy,
                map
            );
        }
    }
}

void send_level_map_message(char *text, MessageFlag flag, LevelMap *map) {
    snprintf(map->message.text, sizeof(map->message.text), "%s", text);
    map->message.flag = flag;

    log_message(text);
}

int generate_map(LevelMap *map, int min_size, int floor, Player *player) {
    if (min_size < 5) min_size = 5;
    if (floor < 1) floor = 1;

    int width = min_size * 2 + (rand() % (min_size / 5 * floor + 1));
    int height = min_size + (rand() % (min_size / 10 * floor + 1));

    // int width = min_size * 2;
    // int height = min_size;

    map->width = width;
    map->height = height;

    // generate_matrix(): внутри - calloc(), то есть изначально все клетки карты = 0 = SPACE_FLAG
    map->map = generate_matrix((unsigned int) height, (unsigned int) width);
    if (map->map == NULL) return 1;

    int v_walls_count = width / 16 - 1;
    int h_walls_count = height / 8 - 1;

    generate_walls(width, height, map->map, v_walls_count, h_walls_count);

    // Покрываем все клетки карты туманом!
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Левый из двух битиков становится 1 - значит клетка закрыта туманом (правый битик - тип клетки (стена/пусто))
            map->map[y][x] |= FOG_FLAG; // FOG_FLAG = (1 << 1) = 0b10
        }
    }

    map->floor = floor;
    map->kills_to_go_count = 2 + floor;

    map->enemies_count = map->kills_to_go_count + min_size / 3 + floor;
    map->chests_count = floor + 2;

    map->spawn = generate_random_point(width, height);
    while (is_wall(map->spawn.x, map->spawn.y, map)) {
        map->spawn = generate_random_point(width, height);
    }

    map->exit = generate_random_point(width, height);
    while (is_wall(map->exit.x, map->exit.y, map) || (map->exit.x == map->spawn.x && map->exit.y == map->spawn.y)) {
        map->exit = generate_random_point(width, height);
    }

    map->player = *player;
    map->player.position = map->spawn;
    map->player.current_floor_kills_count = 0;

    // Клетки вокруг персонажа очищаем от тумана:
    clear_from_fog_around(map->player.position.x, map->player.position.y, map);

    if (generate_chests_arr(map) != 0) return 1;

    if (generate_enemies_arr(map) != 0) return 1;

    // Сообщение о начале игры!
    char message[sizeof(map->message.text)];
    snprintf(message, sizeof(map->message.text), "Добро пожаловать на %d этаж!", floor);
    send_level_map_message(message, MSG_COMMON, map);

    /*
    snprintf(map->message.text, sizeof(map->message.text), "Добро пожаловать на %d этаж!", floor);

    char message[sizeof(map->message.text)];
    snprintf(message, sizeof(map->message.text), "Добро пожаловать на %d этаж!", floor);

    log_message(message);

    map->message.flag = MSG_COMMON;
    */

    return 0;
}

void free_map(LevelMap *map) {
    free_matrix(map->height, map->map);
    map->map = NULL;
    free(map->enemies);
    map->enemies = NULL;
    free(map->chests);
    map->chests = NULL;
}