#include <stdio.h>
#include "utils.h"
int to_file(FILE* file, const OBJ* top) {
    while (top != NULL) {
        char separator = top->next == NULL ? '\n' : ' ';
        if (fprintf(file, "%d%c", top->data, separator) < 0) {
            return 0;
        }
        top = top->next;
    }
    return 1;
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
