#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
typedef struct tag_obj {
    int data;
    struct tag_obj* next;
} OBJ;

OBJ* push(OBJ* top, int data) {
    OBJ* ptr = malloc(sizeof(OBJ));
    if (ptr == NULL) {
        printf("АЛЯЯЯЯРМ: Закончилась оперативка!\n");
        exit(1);
    }
    ptr->data = data;
    ptr->next = top;
    return ptr;
}
OBJ* pop(OBJ* top) {
    if (top == NULL) return top;
    OBJ* ptr_next = top->next;
    free(top);
    return ptr_next;
}
void next(OBJ** top, OBJ** temporary) {
    if (*top == NULL) return;
    *temporary = push(*temporary, (*top)->data);
    *top = pop(*top);
}
void show(OBJ** top) {
    if (*top == NULL) {
        puts("пуст");
        return;
    }

    OBJ* temporary = NULL;
    int size = 0;
    int first = 1;
    for (; *top != NULL; size++, first = 0) {
        if (!first) putchar(' ');
        int value = (*top)->data;
        temporary = push(temporary, value);
        *top = pop(*top);
        printf("%d", value);
    }

    putchar('\n');
    for (int i = 0; i < size; i++) {
        int value = temporary->data;
        *top = push(*top, value);
        temporary = pop(temporary);
    }
}
int get_num() {
    int c;
    int res_num = 0;
    while ((c = getchar()) == ' ');
    if (c == '\n' || c == EOF)
        return -1;
    
    while (isdigit(c)) {
        res_num = res_num*10 + (c - '0');
        c = getchar();
    }
    if (c != ' ' && c != '\n' && c != EOF) {
        printf("Вы ввели что-то не то\n");
        while (c != '\n' && c != EOF) c = getchar();
        return -1;
    }
    if (c == '\n' || c == EOF) ungetc(c, stdin);
    return res_num;
}
void clean_stack(OBJ* top) {
    while (top != NULL) {
        top = pop(top);
    }
}
OBJ* stack() {
    OBJ* top = NULL;
    return top;
}


