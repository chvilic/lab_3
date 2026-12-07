#include <stdio.h>
#include "utils.h"
void to_file(OBJ* top, int count) {
    FILE *my_file = fopen("data.txt", "w");
    if (my_file == NULL) {
        printf("ошибка при открытии файла\n");
    }

    for (int i = 0; i < count; i++) {
        if (my_file != NULL) {
            fprintf(my_file, "%d ", top->data);
        }
        top = pop(top);
    }

    if (my_file != NULL) {
        fclose(my_file);
    }
}
