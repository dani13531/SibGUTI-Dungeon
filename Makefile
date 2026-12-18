# CC = gcc
# # -fsanitize=address может немного замедлять программу -> убрать его в конце
# CFLAGS = -Wall -Wextra -g -fsanitize=address -I.
# SRC = main.c messages/messages.c
# OUT = main

# build:
# 	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

# run: build
# 	./$(OUT)

CC = gcc
# -fsanitize=address может немного замедлять программу -> убрать его в конце
CFLAGS = -Wall -Wextra -g -fsanitize=address -I.
SRC = test/test_run_game.c game/game.c enemies/enemies.c items/items.c map/matrix/matrix.c map/show/show.c map/map.c player/player.c messages/messages.c common/common.c game_app/game_app.c inventory/inventory.c battle/battle.c
OUT = test/test_run_game

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: build
	./$(OUT)
