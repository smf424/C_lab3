#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <stdlib.h>

#include "series.h"
#include "sort.h"

int parse_series(const char *line, Queue *queue) {
    while (*line != '\0') {
        if (isspace((unsigned char)*line)) {
            line++;
            continue;
        }

        int negative = *line == '-';
        if (*line == '+' || *line == '-') {
            line++;
        }
        if (!isdigit((unsigned char)*line)) {
            return SERIES_INVALID;
        }

        int limit = negative ? INT_MIN : -INT_MAX;
        int value = 0;
        while (isdigit((unsigned char)*line)) {
            int digit = *line - '0';
            if (value < limit / 10 || (value == limit / 10 && digit > -(limit % 10))) {
                return SERIES_INVALID;
            }
            value = value * 10 - digit;
            line++;
        }

        if (*line != '\0' && !isspace((unsigned char)*line)) {
            return SERIES_INVALID;
        }
        if (!negative) {
            value = -value;
        }
        if (queue_push(queue, value) != 0) {
            return SERIES_NO_MEMORY;
        }
    }

    if (queue->head == NULL) {
        return SERIES_INVALID;
    }
    return SERIES_OK;
}

int read_series(FILE *input, Queue *queue) {
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length = getline(&line, &capacity, input);
    if (length < 0) {
        free(line);
        if (feof(input) && !ferror(input)) {
            return SERIES_END;
        }
        return SERIES_READ_ERROR;
    }
    Queue new_queue = {0};
    int status = parse_series(line, &new_queue);
    free(line);

    if (status != SERIES_OK) {
        queue_clear(&new_queue);
        return status;
    }

    queue_clear(queue);
    *queue = new_queue;
    return SERIES_OK;
}

int write_series(FILE *output, const Queue *queue) {
    for (const QueueNode *node = queue->head; node != NULL; node = node->next) {
        if (fprintf(output, "%d", node->value) < 0) {
            return SERIES_WRITE_ERROR;
        }
        if (node->next != NULL && fputc(' ', output) == EOF) {
            return SERIES_WRITE_ERROR;
        }
    }

    if (fputc('\n', output) == EOF) {
        return SERIES_WRITE_ERROR;
    }
    return SERIES_OK;
}

int save_result(Queue *queue) {
    if (queue->head == NULL) {
        return SERIES_INVALID;
    }

    // Заменяем старый результат только после успешной записи обеих строк.
    const char *temporary = "result_temp.txt";
    FILE *output = fopen(temporary, "wx");
    if (output == NULL) {
        return SERIES_OPEN_ERROR;
    }

    int status = write_series(output, queue);
    if (status == SERIES_OK) {
        selection_sort(queue);
        status = write_series(output, queue);
    }
    if (fclose(output) == EOF) {
        status = SERIES_WRITE_ERROR;
    }

    if (status == SERIES_OK) {
        if (rename(temporary, "result.txt") == 0) {
            return SERIES_OK;
        }
        status = SERIES_WRITE_ERROR;
    }

    remove(temporary);
    return status;
}

int load_result(const char *filename, Queue *original, Queue *sorted) {
    FILE *input = fopen(filename, "r");
    if (input == NULL) {
        return SERIES_OPEN_ERROR;
    }

    Queue new_original = {0};
    Queue new_sorted = {0};
    int status = read_series(input, &new_original);
    if (status == SERIES_OK) {
        status = read_series(input, &new_sorted);
    }
    if (fclose(input) == EOF && status == SERIES_OK) {
        status = SERIES_READ_ERROR;
    }

    if (status == SERIES_END) {
        status = SERIES_INVALID;
    }
    if (status != SERIES_OK) {
        queue_clear(&new_original);
        queue_clear(&new_sorted);
        return status;
    }

    queue_clear(original);
    queue_clear(sorted);
    *original = new_original;
    *sorted = new_sorted;
    return SERIES_OK;
}
