#ifndef QUEUE_H
#define QUEUE_H

struct QueueNode;

typedef struct {
    struct QueueNode *head;
    struct QueueNode *tail;
} Queue;

// Вернёт 1, если не удалось выделить память.
int queue_push(Queue *queue, int value);

// Вернёт 1, если очередь пуста. NULL вместо value позволяет не сохранять число.
int queue_pop(Queue *queue, int *value);

#endif
