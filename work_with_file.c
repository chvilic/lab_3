#include <stdio.h>
#include "utils.h"
void to_file(const OBJ* top, double time) {
    FILE *my_file;
    int symb;
    my_file = fopen("data.txt", "w");
    if (my_file != NULL) {
        const OBJ* current = top;
        while (current != NULL && current->data != EOF) {
            /*fprintf(my_file, "%d ", current->data);*/
            current = current->next;
        }
        fprintf(my_file, "%lf ", time);
        fclose(my_file);
    } else {
        printf("ошибка при открытии файла\n");
    }
}