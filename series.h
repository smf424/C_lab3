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

// Читает одну строку. При успехе заменяет содержимое очереди, при ошибке не меняет его.
int read_series(FILE *input, Queue *queue);

// Записывает числа через пробел и завершает строку переводом строки.
int write_series(FILE *output, const Queue *queue);

// Сохраняет исходный и отсортированный ряды в result.txt. Сортирует очередь на месте.
int save_result(Queue *queue);

// Загружает два ряда в разные очереди. При ошибке оставляет их без изменений.
int load_result(const char *filename, Queue *original, Queue *sorted);

#endif
