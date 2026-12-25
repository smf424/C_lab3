#include <stdio.h>
#include <time.h>

#include "series.h"
#include "sort.h"

#define FILE_COUNT 6

int measure_file(const char *filename, double *selection_ms, double *hoare_ms) {
    FILE *input = fopen(filename, "r");
    if (input == NULL) {
        return 1;
    }

    Queue selection = {0};
    Queue hoare = {0};
    int first_status = read_series(input, &selection);
    rewind(input);
    int second_status = read_series(input, &hoare);
    fclose(input);

    if (first_status != SERIES_OK || second_status != SERIES_OK) {
        discard_series(&selection);
        discard_series(&hoare);
        return 1;
    }

    clock_t start = clock();
    int selection_status = selection_sort(&selection);
    clock_t middle = clock();
    int status = hoare_sort(&hoare);
    clock_t finish = clock();

    discard_series(&selection);
    discard_series(&hoare);

    *selection_ms = (middle - start) * 1000.0 / CLOCKS_PER_SEC;
    *hoare_ms = (finish - middle) * 1000.0 / CLOCKS_PER_SEC;
    return selection_status != 0 || status != 0;
}

int main(void) {
    int sizes[FILE_COUNT] = {100, 1000, 2000, 5000, 10000, 20000};
    double selection_ms[FILE_COUNT];
    double hoare_ms[FILE_COUNT];

    for (int i = 0; i < FILE_COUNT; i++) {
        char filename[40];
        snprintf(filename, sizeof(filename), "data/n%d.txt", sizes[i]);
        if (measure_file(filename, &selection_ms[i], &hoare_ms[i]) != 0) {
            printf("Не удалось выполнить замер для %s.\n", filename);
            return 1;
        }
    }

    FILE *output = fopen("benchmark.txt", "w");
    if (output == NULL) {
        printf("Не удалось открыть benchmark.txt для записи.\n");
        return 1;
    }

    fprintf(output, "n selection_ms hoare_ms\n");
    for (int i = 0; i < FILE_COUNT; i++) {
        fprintf(output, "%d %.6f %.6f\n", sizes[i], selection_ms[i], hoare_ms[i]);
    }

    if (fclose(output) != 0) {
        printf("Не удалось записать замеры.\n");
        return 1;
    }

    printf("Замеры сохранены в benchmark.txt.\n");
    return 0;
}
