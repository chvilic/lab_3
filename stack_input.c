#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <limits.h>
#include "utils.h"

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
int pop(OBJ** top) {
    if (*top == NULL) {
        fprintf(stderr, "Ошибка: нельзя снять элемент с пустого стека.\n");
        exit(EXIT_FAILURE);
    }

    OBJ* removed = *top;
    int value = removed->data;
    *top = removed->next;
    free(removed);
    return value;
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
        int value = pop(top);
        temporary = push(temporary, value);
        printf("%d", value);
    }

    putchar('\n');
    for (int i = 0; i < size; i++) {
        *top = push(*top, pop(&temporary));
    }
}
int get_num(void) {
    int c;
    do {
        c = getchar();
    } while (c == ' ');

    if (c == '\n' || c == EOF) return -1;

    int number = 0;
    while (isdigit(c)) {
        int digit = c - '0';
        if (number > (INT_MAX - digit) / 10) break;
        number = number * 10 + digit;
        c = getchar();
    }

    if (c != ' ' && c != '\n' && c != EOF) {
        while (c != '\n' && c != EOF) c = getchar();
        return -2;
    }
    if (c == '\n') ungetc(c, stdin);
    return number;
}
void clean_stack(OBJ* top) {
    while (top != NULL) {
        pop(&top);
    }
}
OBJ* stack() {
    OBJ* top = NULL;
    return top;
}

