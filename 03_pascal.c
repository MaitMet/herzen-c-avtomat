#include <stdio.h>
#include <stdlib.h>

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
            for (int k = 0; k < i; k++) {
                free(rows[k]);
            }
            free(rows);
            return 1;
        }

        rows[i][0] = 1;
        rows[i][i] = 1;
        for (int j = 1; j < i; j++) {
            rows[i][j] = rows[i - 1][j - 1] + rows[i - 1][j];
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

    for (int i = 0; i < n; i++) {
        free(rows[i]);
    }
    free(rows);

    return 0;
}
