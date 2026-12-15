#include "common.h"

#include <stdio.h>
#include <termios.h>
#include <unistd.h>


void clear_stdin_buf(void) {
    // Очищаем буфер от некорректного ввода (алгоритм нашёл в интернете)
    // По сути, читаем символы из stdin и выбрасываем их (чтобы выкинуть оттуда символ, введённый вместо числа)
    // --> делаем это до тех пор, пока не встретим \n или EOF (end of file)

    int ch = getchar(); // это как бы символ (getchar() возвращает int)
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
    // Вот и всё! некорректный ввод, висевший в stdin, убрали по символам в ch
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
