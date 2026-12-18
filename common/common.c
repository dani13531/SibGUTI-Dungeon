#include "common/common.h"

#include <stdio.h>
#include <termios.h>
#include <unistd.h>


void clear_output(void) {
    printf("%s", CURSOR_TO_HOME CLEAR_OUTPUT);
}

void set_cursor_home(void) {
    printf("%s", CURSOR_TO_HOME);
}

void print_colored_text(const char *text, const char *color) {
    printf("%s%s%s", color, text, COLOR_RESET);
}

char get_one_user_char(const char *text) {
    if (text != NULL) {
        printf("%s", text);
        fflush(stdout);
    }

    struct termios old_t, new_t;
    tcgetattr(STDIN_FILENO, &old_t); // Сохраняем текущие настройки терминала
    new_t = old_t;

    // Отключаем ожидание Enter (ICANON) и отображение вводимых символов (ECHO)
    new_t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_t);

    char ch = (char)getchar(); // Ждём ОДНО нажатие любой клавиши

    tcsetattr(STDIN_FILENO, TCSANOW, &old_t); // Возвращаем терминал как было!
    return ch;
}
