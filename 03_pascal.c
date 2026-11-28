#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void free_rows(unsigned long long **rows, int count) {
    for (int i = 0; i < count; i++) {
        free(rows[i]);
    }
    free(rows);
}

int main(void) {
    int n;

    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Ошибка: нужно целое неотрицательное число\n");
        return 1;
    }
    if (n == 0) {
        return 0;
    }

    unsigned long long **rows = malloc(n * sizeof(unsigned long long *));
    if (rows == NULL) {
        printf("Ошибка: не хватило памяти\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        rows[i] = malloc((i + 1) * sizeof(unsigned long long));
        if (rows[i] == NULL) {
            printf("Ошибка: не хватило памяти\n");
            free_rows(rows, i);
            return 1;
        }

        rows[i][0] = 1;
        rows[i][i] = 1;
        for (int j = 1; j < i; j++) {
            unsigned long long left = rows[i - 1][j - 1];
            unsigned long long right = rows[i - 1][j];
            if (left > ULLONG_MAX - right) {
                fputs("Ошибка: коэффициент слишком большой\n", stderr);
                free_rows(rows, i + 1);
                return 1;
            }
            rows[i][j] = left + right;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            if (j > 0) {
                printf(" ");
            }
            printf("%llu", rows[i][j]);
        }
        printf("\n");
    }

    free_rows(rows, n);

    return 0;
}
