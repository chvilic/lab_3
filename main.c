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

int main(int argc, char* argv[]) {
    system("chcp 65001");
    srand(time(NULL));
    char flag[10];
    char flag_mode[10];
    char mode[10];
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (i + 1 >= argc) {
                printf("Ошибка: не указан путь к файлу после --file\n");
                break;
            }
            from_file(argv[i + 1]);
            break;
        }
    }
    FILE* data_file = fopen("data.txt", "w");
    if (data_file == NULL) {
        fprintf(stderr, "Не удалось открыть data.txt\n");
    }

    while (1) {
        printf("\nВведите '0' чтобы выйти, '1' чтобы продолжить: ");
        if (scanf(" %9s", flag) != 1) {
            if (feof(stdin) || ferror(stdin)) break;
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
        printf("Введите 1, если хотите рандомно генерировать данные. 2 - если вводите с консоли: ");
        if (scanf(" %9s", mode) != 1) {
            if (feof(stdin) || ferror(stdin)) break;
            clean_input();
            printf("Ошибка ввода\n");
            continue;
        }
        clean_input();
        OBJ* top = stack();
        if (strcmp(mode, "2") == 0) {
            OBJ* original = stack();
            printf("Введите числа через пробел и нажмите Enter\n");
            int num;
            while ((num = get_num()) >= 0) {
                top = push(top, num);
                if (data_file != NULL) {
                    original = push(original, num);
                }
            }
            if (num == -2) {
                puts("Вы ввели что-то не то");
                clean_stack(top);
                clean_stack(original);
                continue;
            }
            printf("Введённый стек (от вершины): ");
            show(&top);
            printf("Отсортированный стек: ");
            top = split_and_merge(top);
            show(&top);
            if (top == NULL) continue;
            if (data_file == NULL) {
                fprintf(stderr, "Не удалось сохранить стек: data.txt не открыт\n");
                clean_stack(top);
                continue;
            }
            int saved = to_file(data_file, &original);
            if (saved) {
                saved = to_file(data_file, &top);
            }
            clean_stack(original);
            clean_stack(top);
            if (fflush(data_file) == EOF || !saved) {
                fprintf(stderr, "Не удалось сохранить оба стека в data.txt\n");
            }
        } else if (strcmp(mode, "1") == 0) {
            if (data_file == NULL) {
                fprintf(stderr, "Не удалось записать замеры: data.txt не открыт\n");
                continue;
            }
            double res1 = tries_merge(5000);
            double res2 = tries_merge(7500);
            double res3 = tries_merge(9000);
            double res4 = tries_merge(10000);
            double res5 = tries_merge(100000);

            fprintf(data_file, "Сортировка слиянием:\n");
            fprintf(data_file, "5000 элементов: %lf\n", res1);
            fprintf(data_file, "7500 элементов: %lf\n", res2);
            fprintf(data_file, "9000 элементов: %lf\n", res3);
            fprintf(data_file, "10000 элементов: %lf\n", res4);
            fprintf(data_file, "100000 элементов: %lf\n", res5);

            double r1 = tries_sort_direction(5000);
            double r2 = tries_sort_direction(7500);
            double r3 = tries_sort_direction(9000);
            double r4 = tries_sort_direction(10000);
            double r5 = tries_sort_direction(100000);

            fprintf(data_file, "Сортировка прямого включения:\n");
            fprintf(data_file, "5000 элементов: %lf\n", r1);
            fprintf(data_file, "7500 элементов: %lf\n", r2);
            fprintf(data_file, "9000 элементов: %lf\n", r3);
            fprintf(data_file, "10000 элементов: %lf\n", r4);
            fprintf(data_file, "100000 элементов: %lf\n", r5);
            if (fflush(data_file) == EOF || ferror(data_file)) {
                fprintf(stderr, "Не удалось записать замеры в data.txt\n");
            }
        } else {
            puts("Ошибка ввода");
        }

    }
    if (data_file != NULL && fclose(data_file) == EOF) {
        fprintf(stderr, "Не удалось закрыть data.txt\n");
    }
    printf("До свидания\n");
    return 0;
}
