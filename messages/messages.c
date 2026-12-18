#include <stdio.h>

#include "messages/messages.h"

#define LOG_FILE "log.txt"

static FILE *log_file = NULL;
static int log_error_reported = 0;

static int log_ensure_open(void) {
    if (log_file != NULL) {
        return 1;
    }

    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        if (!log_error_reported) {
            perror(LOG_FILE);
            log_error_reported = 1;
        }
        return 0;
    }

    return 1;
}

void log_init(void) {
    log_close();

    // "w" — новый журнал на каждый запуск. Если нужна история между запусками, заменить на "a".
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        if (!log_error_reported) {
            perror(LOG_FILE);
            log_error_reported = 1;
        }
    }
}

void log_message(const char *message) {
    if (message == NULL || !log_ensure_open()) {
        return;
    }

    fprintf(log_file, "%s\n", message);
    fflush(log_file); // чтобы строки не потерялись при аварийном выходе
}

void log_close(void) {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}