#ifndef UTILS_H
#define UTILS_H
typedef struct tag_obj {
    int data;
    struct tag_obj* next;
} OBJ;
int stack_len(OBJ** top);
OBJ* push(OBJ* top, int data);
OBJ* stack();
void show(OBJ** top);
int get_num();
/* Записывает и удаляет все count элементов стека. */
void to_file(OBJ* top, int count);
void clean_stack(OBJ* top);
OBJ* swap(OBJ* top, OBJ* one, OBJ* two);
OBJ* sort_direct_connection(OBJ* top);
OBJ* merge(OBJ* one, OBJ* two);
OBJ* split_and_merge(OBJ* top);
void next(OBJ** top, OBJ** temporary);
OBJ* pop(OBJ* top);
#endif
