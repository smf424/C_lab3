#include <stdio.h>
#include <string.h>

#include "series.h"

void print_series(const char *label, Queue *queue) {
    printf("%s", label);
    write_series(stdout, queue);
}

int show_saved_result(const char *filename) {
    Queue original = {0};
    Queue sorted = {0};
    int status = load_result(filename, &original, &sorted);
    if (status != SERIES_OK) {
        printf("Не удалось прочитать два ряда из файла %s (код %d).\n", filename, status);
        return status;
    }

    print_series("Исходный ряд: ", &original);
    print_series("Отсортированный ряд: ", &sorted);

    discard_series(&original);
    discard_series(&sorted);
    return SERIES_OK;
}

int run_interactive(void) {
    int repeat = 1;
    while (repeat) {
        Queue queue = {0};
        printf("Введите целые числа через пробел: ");

        int status = read_series(stdin, &queue);
        if (status == SERIES_END) {
            return SERIES_OK;
        }
        if (status == SERIES_INVALID) {
            printf("Введите хотя бы одно целое число в диапазоне int.\n");
            continue;
        }
        if (status != SERIES_OK) {
            printf("Не удалось прочитать ряд (код %d).\n", status);
            return status;
        }

        status = save_result(&queue);
        if (status != SERIES_OK) {
            printf("Не удалось сохранить результат (код %d).\n", status);
            discard_series(&queue);
            return status;
        }

        print_series("Отсортированный ряд: ", &queue);
        discard_series(&queue);
        printf("Результат сохранён в result.txt.\nПовторить? [Y/N]: ");

        char answer;
        if (scanf("%c", &answer) != 1 || answer != 'Y') {
            break;
        }
        repeat = getchar() == '\n';
    }

    return SERIES_OK;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        return run_interactive();
    }
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return show_saved_result(argv[2]);
    }

    printf("Использование: %s [--file имя_файла]\n", argv[0]);
    return 1;
}
