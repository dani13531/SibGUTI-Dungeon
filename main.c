#include <stdlib.h>
#include <time.h>

// #include "map/map.h"
#include "messages/messages.h"
// #include "player/player.h"

int main(void) {
  srand(time(NULL));

  log_init();
  atexit(log_close);

  log_message("Игра запущена");

  // ... игровой цикл ...

  log_message("Игра завершена");
  return 0;
}