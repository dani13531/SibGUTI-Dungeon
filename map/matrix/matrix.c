#include "map/matrix/matrix.h"

#include <stdio.h>
#include <stdlib.h>
#include "common/common.h"

static void print_calloc_error() {
    printf("%s:( Упс! Что-то пошло не так с выделением памяти... (Перезапустите игру)\n%s", COLOR_RED, COLOR_RESET);
}

int **generate_matrix(unsigned int rows_count, unsigned int columns_count) {
    int **matrix = calloc(rows_count, sizeof(int *));
    if (matrix == NULL) {
        print_calloc_error();
        return NULL;
    }
    for (unsigned int i = 0; i < rows_count; i++) {
        matrix[i] = calloc(columns_count, sizeof(int));
        if (matrix[i] == NULL) {
            while (i--) {
                free(matrix[i]);
                matrix[i] = NULL;
            }
            free(matrix);
            matrix = NULL;

            print_calloc_error();
            return NULL;
        }
    }

    return matrix;
}

void free_matrix(unsigned int rows_count, int **matrix) {
    for (unsigned int i = 0; i < rows_count; i++) {
        free(matrix[i]);
    }
    free(matrix);
}