#include <stdio.h>
#include <stdlib.h>

int is_even(int x) {
    return x % 2 == 0;
}

int is_negative(int x) {
    return x < 0;
}

int *filter(int *arr, size_t n, int (*pred)(int), size_t *outCount) {
    int *result = malloc(n * sizeof(int));
    size_t count = 0;

    if (result == NULL) {
        *outCount = 0;
        return NULL;
    }

    for (size_t i = 0; i < n; i++) {
        if (pred(arr[i])) {
            result[count] = arr[i];
            count++;
        }
    }

    *outCount = count;
    return result;
}

void print_numbers(const char *title, int *arr, size_t count) {
    printf("%s", title);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int n;

    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Ошибка: нужно целое неотрицательное число\n");
        return 1;
    }
    if (n == 0) {
        printf("Even:\n");
        printf("Negative:\n");
        return 0;
    }

    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Ошибка: не хватило памяти\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arr[i]) != 1) {
            printf("Ошибка: нужно ввести %d целых чисел\n", n);
            free(arr);
            return 1;
        }
    }

    size_t evenCount, negativeCount;
    int *even = filter(arr, n, is_even, &evenCount);
    int *negative = filter(arr, n, is_negative, &negativeCount);

    if (even == NULL || negative == NULL) {
        printf("Ошибка: не хватило памяти\n");
        free(even);
        free(negative);
        free(arr);
        return 1;
    }

    print_numbers("Even:", even, evenCount);
    print_numbers("Negative:", negative, negativeCount);

    free(even);
    free(negative);
    free(arr);

    return 0;
}
