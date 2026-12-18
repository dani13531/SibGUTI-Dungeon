#pragma once

#define COLOR_BLUE "\x1b[34m"
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_GREY "\x1b[90m"
#define COLOR_BLACK "\x1b[30m"

#define COLOR_BLUE_BG "\x1b[44m"
#define COLOR_RED_BG "\x1b[41m"
#define COLOR_GREEN_BG "\x1b[42m"
#define COLOR_YELLOW_BG "\x1b[43m"
#define COLOR_MAGENTA_BG "\x1b[45m"
#define COLOR_WHITE_BG "\x1b[47m"
#define COLOR_GREY_BG "\x1b[100m"
#define COLOR_BLACK_BG "\x1b[40m"

#define COLOR_RESET "\x1b[0m"
#define CURSOR_TO_HOME "\033[H"
#define CLEAR_OUTPUT "\033[J"

typedef struct Point {
    int x;
    int y;
} Point;

void clear_output(void);

void set_cursor_home(void);

void print_colored_text(const char *text, const char *color);

char get_one_user_char(const char *text);
