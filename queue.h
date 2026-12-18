#ifndef QUEUE_H
#define QUEUE_H

typedef struct QueueNode {
    int value;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
} Queue;

// Вернёт 1, если не удалось выделить память.
int queue_push(Queue *queue, int value);

// Вернёт 1, если очередь пуста. NULL вместо value позволяет не сохранять число.
int queue_pop(Queue *queue, int *value);

void queue_clear(Queue *queue);

#endif
