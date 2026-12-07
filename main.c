#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"
#define BUFFER 100


double tries_merge(int counts) {
    OBJ* top = stack();
    
    for (long long i = 0; i < counts; i++) {
        int random_number = rand();
        top = push(top, (int)(random_number % (counts - 1) + 1)); 
    }
    double start_time = clock();
    OBJ* sort = split_and_merge(top);
    double end_time = clock();
    double time = 1000.0 * (double)(end_time - start_time) / CLOCKS_PER_SEC;
    clean_stack(sort);
    return time;
}
double tries_sort_direction(int counts) {
    OBJ* top = stack();
        for (long long i = 0; i < counts; i++) {
        int random_number = rand();
        top = push(top, (int)(random_number % (counts - 1) + 1)); 
    }
    double start_time = clock();
    OBJ* sort = sort_direct_connection(top);
    double end_time = clock();
    double time = 1000.0 * (double)(end_time - start_time) / CLOCKS_PER_SEC;
    clean_stack(sort);
    return time;
}
void clean_input(void) {
    char buf[BUFFER];
    fgets(buf, sizeof(buf), stdin);
}
int stack_len(OBJ** top) {
    int n = 0;
    OBJ* temporary = NULL;

    while (*top != NULL) {
        temporary = push(temporary, (*top)->data);
        *top = pop(*top);
        n++;
    }

    while (temporary != NULL) {
        *top = push(*top, temporary->data);
        temporary = pop(temporary);
    }

    return n;
}
int main() {
    system("chcp 65001");
    srand(time(NULL));
    char flag[10];
    char flag_mode[10];
    int c;
    char mode[10];
    while (1) {
        printf("\nВведите '0' чтобы выйти, '1' чтобы продолжить: ");
        if (scanf(" %9s", flag) != 1) {
            clean_input();
            printf("Ошибка ввода\n");
            continue;
        }
        clean_input();

        if (strcmp(flag, "0") == 0) {
            break;
        }
        if (strcmp(flag, "1") != 0) {
            printf("Вы ввели что-то не то\n");
            continue;
        }
        printf("Введите 1, если хотите рандомно генерировать данные. 2 - если вводите с консоли\n");
        if (scanf(" %9s", mode) != 1) {
            clean_input();
            printf("Ошибка ввода\n");
            continue;
        }
        clean_input();
        /* Добавление чисел в стек*/
        OBJ* top = stack();
        if (strcmp(mode, "2") == 0) {
            int count = 0;
            printf("Введите числа через пробел и нажмите Enter\n");
            while (1) {
                c = getchar();
                if (c == '\n' || c == EOF) break;
                ungetc(c, stdin);

                int num = get_num();
                if (num == -1) break;

                top = push(top, num);
                count++;
            }
            printf("Введённый стек (от вершины): ");
            show(&top);
            to_file(top, count);
        } else if (strcmp(mode, "1") == 0) {
            FILE *my_file = fopen("data.txt", "w"); 
            if (my_file == NULL) {
                printf("Ошибка открытия файла!\n");
                return 1;
            }
            double res1 = tries_merge(5000);
            double res2 = tries_merge(7500);
            double res3 = tries_merge(9000);
            double res4 = tries_merge(10000);
            double res5 = tries_merge(100000);

            fprintf(my_file, "Сортировка слиянием:\n");
            fprintf(my_file, "5000 элементов: %lf\n", res1);
            fprintf(my_file, "7500 элементов: %lf\n", res2);
            fprintf(my_file, "9000 элементов: %lf\n", res3);
            fprintf(my_file, "10000 элементов: %lf\n", res4);
            fprintf(my_file, "100000 элементов: %lf\n", res5);

            double r1 = tries_sort_direction(5000);
            double r2 = tries_sort_direction(7500);
            double r3 = tries_sort_direction(9000);
            double r4 = tries_sort_direction(10000);
            double r5 = tries_sort_direction(100000);

            fprintf(my_file, "Сортировка прямого включения:\n");
            fprintf(my_file, "5000 элементов: %lf\n", r1);
            fprintf(my_file, "7500 элементов: %lf\n", r2);
            fprintf(my_file, "9000 элементов: %lf\n", r3);
            fprintf(my_file, "10000 элементов: %lf\n", r4);
            fprintf(my_file, "100000 элементов: %lf\n", r5);
            

            fclose(my_file); 

        }

    }
    printf("До свидания\n");
    return 0;
}
