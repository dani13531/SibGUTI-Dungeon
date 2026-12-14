#include "game/game.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    srand(time(NULL));
    setvbuf(stdout, NULL, _IOFBF, 8192); // Копим вывод в буфер 8 КБ

    run_game(25, 1);

    return 0;
}