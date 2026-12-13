#pragma once

typedef struct Point {
    int x;
    int y;
} Point;

void clear_stdin_buf(void);

char get_one_user_char(char *text);
