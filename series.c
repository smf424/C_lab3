#include <ctype.h>
#include <limits.h>
#include <stdlib.h>

#include "series.h"
#include "sort.h"

void discard_series(Queue *queue) {
    while (queue_pop(queue, NULL) == 0) {
    }
}

int move_series(Queue *from, Queue *to) {
    int value;
    while (queue_pop(from, &value) == 0) {
        if (queue_push(to, value) != 0) {
            return SERIES_NO_MEMORY;
        }
    }
    return SERIES_OK;
}

int parse_series(const char *line, Queue *queue) {
    int has_values = 0;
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
        has_values = 1;
    }

    if (!has_values) {
        return SERIES_INVALID;
    }
    return SERIES_OK;
}

int read_series(FILE *input, Queue *queue) {
    int ch = fgetc(input);
    if (ch == EOF) {
        return ferror(input) ? SERIES_READ_ERROR : SERIES_END;
    }

    unsigned int capacity = 128;
    unsigned int length = 0;
    char *line = malloc(capacity);
    if (line == NULL) {
        return SERIES_NO_MEMORY;
    }

    while (ch != '\n' && ch != EOF) {
        // Оставляем место для завершающего нулевого символа.
        if (length == capacity - 1) {
            if (capacity > UINT_MAX / 2) {
                free(line);
                return SERIES_NO_MEMORY;
            }
            capacity *= 2;
            char *larger_line = realloc(line, capacity);
            if (larger_line == NULL) {
                free(line);
                return SERIES_NO_MEMORY;
            }
            line = larger_line;
        }
        line[length++] = (char)ch;
        ch = fgetc(input);
    }

    if (ch == EOF && ferror(input)) {
        free(line);
        return SERIES_READ_ERROR;
    }
    line[length] = '\0';

    Queue new_queue = {0};
    int status = parse_series(line, &new_queue);
    free(line);

    if (status == SERIES_OK) {
        discard_series(queue);
        status = move_series(&new_queue, queue);
        if (status != SERIES_OK) {
            discard_series(queue);
        }
    }
    discard_series(&new_queue);
    return status;
}

int write_series(FILE *output, Queue *queue) {
    Queue buffer = {0};
    int value;
    int first = 1;
    int status = SERIES_OK;
    while (queue_pop(queue, &value) == 0) {
        if (queue_push(&buffer, value) != 0) {
            discard_series(&buffer);
            discard_series(queue);
            return SERIES_NO_MEMORY;
        }
        if (status == SERIES_OK && fprintf(output, "%s%d", first ? "" : " ", value) < 0) {
            status = SERIES_WRITE_ERROR;
        }
        first = 0;
    }

    if (first) {
        return SERIES_INVALID;
    }
    if (move_series(&buffer, queue) != SERIES_OK) {
        discard_series(&buffer);
        discard_series(queue);
        return SERIES_NO_MEMORY;
    }
    if (status == SERIES_OK && fputc('\n', output) == EOF) {
        status = SERIES_WRITE_ERROR;
    }
    return status;
}

int save_result(Queue *queue) {
    const char *temporary = "result_temp.txt";
    FILE *output = fopen(temporary, "wx");
    if (output == NULL) {
        return SERIES_OPEN_ERROR;
    }

    int status = write_series(output, queue);
    if (status == SERIES_OK) {
        if (selection_sort(queue) != 0) {
            status = SERIES_NO_MEMORY;
        } else {
            status = write_series(output, queue);
        }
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
    if (status == SERIES_OK) {
        discard_series(original);
        discard_series(sorted);
        status = move_series(&new_original, original);
        if (status == SERIES_OK) {
            status = move_series(&new_sorted, sorted);
        }
        if (status != SERIES_OK) {
            discard_series(original);
            discard_series(sorted);
        }
    }

    discard_series(&new_original);
    discard_series(&new_sorted);
    return status;
}
