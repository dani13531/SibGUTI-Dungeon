#include "common.h"

#include <stdio.h>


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

char get_one_user_char(char *text) {
    char ch;
    printf("%s", text);
    scanf(" %c", &ch);

    clear_stdin_buf();

    return ch;
}
