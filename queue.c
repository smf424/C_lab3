#include <stdlib.h>

#include "queue.h"

int queue_push(Queue *queue, int value) {
    QueueNode *node = malloc(sizeof(QueueNode));
    if (node == NULL) {
        return 1;
    }

    node->value = value;
    node->next = NULL;

    if (queue->tail == NULL) {
        queue->head = node;
    } else {
        queue->tail->next = node;
    }
    queue->tail = node;

    return 0;
}

int queue_pop(Queue *queue, int *value) {
    QueueNode *first = queue->head;
    if (first == NULL) {
        return 1;
    }

    if (value != NULL) {
        *value = first->value;
    }

    queue->head = first->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(first);

    return 0;
}

void queue_clear(Queue *queue) {
    while (queue->head != NULL) {
        queue_pop(queue, NULL);
    }
}
