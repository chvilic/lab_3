#include <stdio.h>
#include "utils.h"
int to_file(FILE* file, OBJ** top) {
    if (*top == NULL) return 1;

    const char* separator = "";
    while (*top != NULL) {
        if (fprintf(file, "%s%d", separator, (*top)->data) < 0) {
            return 0;
        }
        pop(top);
        separator = " ";
    }
    return fputc('\n', file) != EOF;
}

void from_file(char* file_name) {
    FILE *my_file = fopen(file_name, "r");
    if (my_file == NULL) {
        printf("ошибка при открытии файла\n");
        return;
    }
    int c;
    while ((c = fgetc(my_file)) != EOF) {
        putchar(c);
    }
    if (ferror(my_file)) {
        fprintf(stderr, "Не удалось прочитать файл %s\n", file_name);
    }
    fclose(my_file);
}
