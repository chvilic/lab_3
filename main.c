#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"
#define BUFFER 100


double tries_merge(int counts) {
    OBJ* top = stack();
    long long limit = 1;
    for (int i = 0; i < counts; i++) {
        limit *= 10;
    }
    if (limit > 1000000) limit = 1000000; 
    for (long long i = 0; i < limit; i++) {
        int random_number = rand();
        top = push(top, (int)(random_number % (limit - 1) + 1)); 
    }
    clock_t start_time = clock();
    OBJ* sort = split_and_merge(top);
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    to_file(sort, elapsed_time);
    clean_stack(sort);
    return elapsed_time;
}
double tries_sort_direction(int counts) {
    OBJ* top = stack();
    long long limit = 1;
    for (int i = 0; i < counts; i++) {
        limit *= 10;
    }
    if (limit > 1000000) limit = 1000000; 
    for (long long i = 0; i < limit; i++) {
        int random_number = rand();
        top = push(top, (int)(random_number % (limit - 1) + 1)); 
    }
    clock_t start_time = clock();
    OBJ* sort = sort_direct_connection(top);
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    to_file(sort, elapsed_time);
    clean_stack(sort);
    return elapsed_time;
}
void clean_input(void) {
    char buf[BUFFER];
    fgets(buf, sizeof(buf), stdin);
}
int stack_len(const OBJ* top) {
    int n = 0;
    while (top) {
        n++;
        top = top->next;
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
            printf("Вводите числа для добавления их в стек\n");
            while (1) {
                c = getchar();
                if (c == '\n' || c == EOF) break;
                ungetc(c, stdin);

                int num = get_num();
                if (num == -1) break;

                top = push(top, num);
            }
        } else if (strcmp(mode, "1") == 0) {
            FILE *my_file = fopen("data.txt", "w"); 
            if (my_file == NULL) {
                printf("Ошибка открытия файла!\n");
                return 1;
            }
            double res1 = tries_merge(1);
            double res2 = tries_merge(2);
            double res3 = tries_merge(3);
            double res4 = tries_merge(4);
            double res5 = tries_merge(5);

            fprintf(my_file, "Сортировка слиянием:\n");
            fprintf(my_file, "10 элементов: %lf\n", res1);
            fprintf(my_file, "100 элементов: %lf\n", res2);
            fprintf(my_file, "1000 элементов: %lf\n", res3);
            fprintf(my_file, "10000 элементов: %lf\n", res4);
            fprintf(my_file, "100000 элементов: %lf\n", res5);

            fclose(my_file); 
            printf("Сортировкой прямого включения:\n");
            /*printf("10 элементов: %lf сек.\n", tries_sort_direction(1));
            printf("100 элементов: %lf сек.\n", tries_sort_direction(2));
            printf("1000 элементов: %lf сек.\n", tries_sort_direction(3));
            printf("10000 элементов: %lf сек.\n", tries_sort_direction(4));
            printf("100000 элементов: %lf сек.\n", tries_sort_direction(5));*/

        }

    }
    printf("До свидания\n");
    return 0;
}