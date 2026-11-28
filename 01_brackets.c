#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char *stack = NULL;
    size_t size = 0;
    size_t capacity = 0;
    int valid = 1;
    int ch;

    while ((ch = getchar()) != EOF && ch != '\n') {
        char closing = '\0';
        switch (ch) {
            case '(': closing = ')'; break;
            case '[': closing = ']'; break;
            case '{': closing = '}'; break;
        }

        if (closing != '\0') {
            if (size == capacity) {
                if (capacity > SIZE_MAX / 2) {
                    free(stack);
                    fputs("Ошибка: слишком длинное выражение\n", stderr);
                    return 1;
                }
                size_t new_capacity = capacity == 0 ? 16 : capacity * 2;
                char *new_stack = realloc(stack, new_capacity);
                if (new_stack == NULL) {
                    free(stack);
                    fputs("Ошибка: не хватило памяти\n", stderr);
                    return 1;
                }
                stack = new_stack;
                capacity = new_capacity;
            }
            stack[size] = closing;
            size++;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (size == 0 || stack[size - 1] != ch) {
                valid = 0;
                break;
            }
            size--;
        }
    }

    if (ferror(stdin)) {
        free(stack);
        fputs("Ошибка чтения выражения\n", stderr);
        return 1;
    }

    puts(valid && size == 0 ? "YES" : "NO");
    free(stack);
    return 0;
}
