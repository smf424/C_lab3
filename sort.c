#include <limits.h>
#include <stddef.h>

#include "series.h"
#include "sort.h"

int selection_pass(Queue *queue, Queue *buffer, Queue *sorted, int minimum) {
    int value;
    while (queue_pop(queue, &value) == 0) {
        // Меньшее число оставляем кандидатом, второе кладём в буфер.
        if (value < minimum) {
            int previous_minimum = minimum;
            minimum = value;
            value = previous_minimum;
        }
        if (queue_push(buffer, value) != 0) {
            return 1;
        }
    }

    if (queue_push(sorted, minimum) != 0) {
        return 1;
    }
    return move_series(buffer, queue) != SERIES_OK;
}

int selection_sort(Queue *queue) {
    Queue buffer = {0};
    Queue sorted = {0};
    int first;

    while (queue_pop(queue, &first) == 0) {
        if (selection_pass(queue, &buffer, &sorted, first) != 0) {
            discard_series(&buffer);
            discard_series(&sorted);
            return 1;
        }
    }

    int failed = move_series(&sorted, queue) != SERIES_OK;
    discard_series(&sorted);
    return failed;
}

int read_middle_value(Queue *queue, unsigned int count, int *pivot) {
    // После полного оборота все числа снова стоят на исходных местах.
    for (unsigned int i = 0; i < count; i++) {
        int value;
        if (queue_pop(queue, &value) != 0 || queue_push(queue, value) != 0) {
            return 1;
        }
        if (i == (count - 1) / 2) {
            *pivot = value;
        }
    }
    return 0;
}

int hoare_partition(Queue *queue, unsigned int count, unsigned int *border) {
    unsigned int left = 0;
    unsigned int right = count - 1;
    int pivot;
    if (read_middle_value(queue, count, &pivot) != 0) {
        return 1;
    }

    while (1) {
        unsigned int left_stop = count;
        unsigned int right_stop = count;
        int left_value = 0;
        int right_value = 0;

        // Первый оборот: ищем первую остановку слева и последнюю справа.
        for (unsigned int i = 0; i < count; i++) {
            int value;
            if (queue_pop(queue, &value) != 0 || queue_push(queue, value) != 0) {
                return 1;
            }
            if (i >= left && left_stop == count && value >= pivot) {
                left_stop = i;
                left_value = value;
            }
            if (i <= right && value <= pivot) {
                right_stop = i;
                right_value = value;
            }
        }
        if (left_stop == count || right_stop == count) {
            return 1;
        }
        if (left_stop >= right_stop) {
            *border = right_stop;
            return 0;
        }

        // Второй оборот: возвращаем найденные числа на позиции друг друга.
        for (unsigned int i = 0; i < count; i++) {
            int value;
            if (queue_pop(queue, &value) != 0) {
                return 1;
            }
            if (i == left_stop) {
                value = right_value;
            } else if (i == right_stop) {
                value = left_value;
            }
            if (queue_push(queue, value) != 0) {
                return 1;
            }
        }
        left = left_stop + 1;
        right = right_stop - 1;
    }
}

int hoare_sort_counted(Queue *queue, unsigned int count) {
    if (count < 2) {
        return 0;
    }

    unsigned int border;
    if (hoare_partition(queue, count, &border) != 0) {
        return 1;
    }

    Queue left = {0};
    Queue right = {0};
    unsigned int left_count = border + 1;
    for (unsigned int i = 0; i < left_count; i++) {
        int value;
        if (queue_pop(queue, &value) != 0 || queue_push(&left, value) != 0) {
            discard_series(&left);
            return 1;
        }
    }

    // Исходная очередь опустеет. Вернём в неё левую часть, затем правую.
    int failed = move_series(queue, &right) != SERIES_OK
              || hoare_sort_counted(&left, left_count) != 0
              || hoare_sort_counted(&right, count - left_count) != 0
              || move_series(&left, queue) != SERIES_OK
              || move_series(&right, queue) != SERIES_OK;

    discard_series(&left);
    discard_series(&right);
    return failed;
}

int hoare_sort(Queue *queue) {
    Queue buffer = {0};
    unsigned int count = 0;
    int value;

    while (queue_pop(queue, &value) == 0) {
        if (count == UINT_MAX || queue_push(&buffer, value) != 0) {
            discard_series(&buffer);
            return 1;
        }
        count++;
    }

    if (move_series(&buffer, queue) != SERIES_OK) {
        discard_series(&buffer);
        return 1;
    }
    return hoare_sort_counted(queue, count);
}
