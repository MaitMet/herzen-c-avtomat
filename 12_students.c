#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char surname[100];
    Date birth;
} Student;

int compare_dates(Date a, Date b) {
    if (a.year != b.year) {
        return a.year < b.year ? -1 : 1;
    }
    if (a.month != b.month) {
        return a.month < b.month ? -1 : 1;
    }
    if (a.day != b.day) {
        return a.day < b.day ? -1 : 1;
    }
    return 0;
}

int compare_students(const void *p1, const void *p2) {
    const Student *s1 = p1;
    const Student *s2 = p2;
    int result = compare_dates(s1->birth, s2->birth);

    if (result != 0) {
        return result;
    }
    return strcmp(s1->surname, s2->surname);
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

    Student *students = malloc(n * sizeof(Student));
    if (students == NULL) {
        printf("Ошибка: не хватило памяти\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        Student *student = &students[i];
        if (scanf("%99s %d %d %d", student->surname, &student->birth.day,
                  &student->birth.month, &student->birth.year) != 4) {
            printf("Ошибка: неверные данные студента номер %d\n", i + 1);
            free(students);
            return 1;
        }
    }

    qsort(students, n, sizeof(Student), compare_students);

    for (int i = 0; i < n; i++) {
        const Student *student = &students[i];
        printf("%s %d %d %d\n", student->surname, student->birth.day,
               student->birth.month, student->birth.year);
    }

    free(students);

    return 0;
}
