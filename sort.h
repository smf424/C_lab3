#ifndef SORT_H
#define SORT_H

#include "queue.h"

// 0 — успех, 1 — не удалось выделить память. При ошибке очередь может измениться.
int selection_sort(Queue *queue);
// Также вернёт 1, если количество элементов не помещается в unsigned int.
int hoare_sort(Queue *queue);

#endif
