#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>

typedef struct tag_obj {
    int data;
    struct tag_obj* next;
} OBJ;
int stack_len(OBJ** top);
OBJ* push(OBJ* top, int data);
OBJ* stack();
void show(OBJ** top);
int get_num();
/* Записывает один стек в открытый файл. Возвращает 1 при успехе, 0 при ошибке. */
int to_file(FILE* file, const OBJ* top);
void clean_stack(OBJ* top);
OBJ* swap(OBJ* top, OBJ* one, OBJ* two);
OBJ* sort_direct_connection(OBJ* top);
OBJ* merge(OBJ* one, OBJ* two);
OBJ* split_and_merge(OBJ* top);
void next(OBJ** top, OBJ** temporary);
OBJ* pop(OBJ* top);
void from_file(char* file_name);
#endif
