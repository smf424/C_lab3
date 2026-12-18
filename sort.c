#include <limits.h>
#include <stdlib.h>

#include "sort.h"

void swap_values(QueueNode *a, QueueNode *b) {
    int temp = a->value;
    a->value = b->value;
    b->value = temp;
}

void selection_sort(Queue *queue) {
    for (QueueNode *first = queue->head; first != NULL; first = first->next) {
        QueueNode *min = first;
        for (QueueNode *node = first->next; node != NULL; node = node->next) {
            if (node->value < min->value) {
                min = node;
            }
        }

        swap_values(first, min);
    }
}

unsigned int hoare_partition(QueueNode *nodes[], unsigned int left, unsigned int right) {
    int pivot = nodes[left + (right - left) / 2]->value;

    while (1) {
        while (nodes[left]->value < pivot) {
            left++;
        }
        while (nodes[right]->value > pivot) {
            right--;
        }

        if (left >= right) {
            return right;
        }

        swap_values(nodes[left], nodes[right]);
        left++;
        right--;
    }
}

void hoare_sort_range(QueueNode *nodes[], unsigned int left, unsigned int right) {
    while (left < right) {
        unsigned int border = hoare_partition(nodes, left, right);

        // Меньшую часть сортируем рекурсивно, большую — в этом же цикле.
        if (border - left + 1 < right - border) {
            hoare_sort_range(nodes, left, border);
            left = border + 1;
        } else {
            hoare_sort_range(nodes, border + 1, right);
            right = border;
        }
    }
}

int hoare_sort(Queue *queue) {
    unsigned int count = 0;
    for (QueueNode *node = queue->head; node != NULL; node = node->next) {
        if (count == UINT_MAX) {
            return 1;
        }
        count++;
    }
    if (count < 2) {
        return 0;
    }

    QueueNode **nodes = calloc(count, sizeof(QueueNode *));
    if (nodes == NULL) {
        return 1;
    }

    unsigned int i = 0;
    for (QueueNode *node = queue->head; node != NULL; node = node->next) {
        nodes[i] = node;
        i++;
    }

    hoare_sort_range(nodes, 0, count - 1);
    free(nodes);
    return 0;
}
