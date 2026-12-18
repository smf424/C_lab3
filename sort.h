#ifndef SORT_H
#define SORT_H

#include "queue.h"

void selection_sort(Queue *queue);

// Вернёт 1, если очередь слишком велика или не удалось выделить память.
int hoare_sort(Queue *queue);

#endif
