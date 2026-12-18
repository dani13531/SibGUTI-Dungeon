#include "game_app/game_app.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "common/common.h"
#include "messages/messages.h"
#include "game/game.h"

void show_developers_info(void) {
    printf("Тут пока пусто...\n");
}

void show_menu(void) {
    print_colored_text("\n  Меню:\n", COLOR_BLUE);
    print_colored_text(MENU_TEXT, COLOR_WHITE);
    printf("\n");
}

int run_app(int game_map_size) {
    srand(time(NULL));
    setvbuf(stdout, NULL, _IOFBF, 8192); // Копим вывод в буфер 8 КБ
    log_init();

    clear_output();

    print_colored_text(GREETING_TEXT " ", COLOR_YELLOW);
    print_colored_text(GAME_NAME, COLOR_MAGENTA);
    print_colored_text("!!!\n", COLOR_MAGENTA);

    show_menu();
    fflush(stdout); // !
    char user_menu_point = get_one_user_char("> ");

    while (user_menu_point != EXIT_POINT) {
        switch (user_menu_point) {
            case NEW_GAME_POINT:
                log_message("Игра началась!");
                if (run_game(game_map_size, 1, 5) == 1) return 1;
                log_message("Игра завершена!");
                break;

            case DEVELOPERS_POINT:
                show_developers_info();
                print_colored_text(ENTER_CHAR_TEXT, COLOR_YELLOW);
                fflush(stdout);
                get_one_user_char("\n> ");
                break;
        }

        clear_output();
        show_menu();
        fflush(stdout); // !
        user_menu_point = get_one_user_char("> ");
    }

    print_colored_text(GOODBYE_TEXT, COLOR_GREEN);
    printf("\n");
    fflush(stdout);

    log_close();
    return 0;
}