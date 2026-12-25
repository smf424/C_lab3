#ifndef SERIES_H
#define SERIES_H

#include <stdio.h>

#include "queue.h"

enum {
    SERIES_OK = 0,
    SERIES_INVALID,
    SERIES_END,
    SERIES_READ_ERROR,
    SERIES_NO_MEMORY,
    SERIES_WRITE_ERROR,
    SERIES_OPEN_ERROR
};

void discard_series(Queue *queue);
int move_series(Queue *from, Queue *to);

// Читает одну строку и заменяет очередь. Неверный ввод её не меняет.
int read_series(FILE *input, Queue *queue);

// Записывает непустой ряд. После успешной записи порядок очереди сохраняется.
int write_series(FILE *output, Queue *queue);

// Сохраняет исходный и отсортированный ряды в result.txt. Сортирует очередь на месте.
int save_result(Queue *queue);

// Загружает два ряда в разные очереди. Не меняет их при ошибке чтения.
int load_result(const char *filename, Queue *original, Queue *sorted);

#endif
