#pragma once

#define GAME_NAME "СибГУТИ Данжен"
#define GREETING_TEXT "Добро пожаловать в"
#define MENU_TEXT "1. Новая игра\n2. О разработчиках\n3. Выход\n"
#define ENTER_CHAR_TEXT "Введите любой символ для выхода"
#define GOODBYE_TEXT "Спасибо за игру, возвращайся!"

typedef enum MenuPoint {
    NEW_GAME_POINT = '1',
    DEVELOPERS_POINT = '2',
    EXIT_POINT = '3'
} MenuPoint;

void show_developers_info(void);

void show_menu(void);

int run_app(int game_map_size);