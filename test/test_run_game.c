#include "game/game.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "messages/messages.h"

int main() {
    srand(time(NULL));
    setvbuf(stdout, NULL, _IOFBF, 8192); // Копим вывод в буфер 8 КБ
    log_init();

    log_message("Игра началась!");
    run_game(25, 1);

    log_close();
    return 0;
}