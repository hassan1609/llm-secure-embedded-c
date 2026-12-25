#include "task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static bool is_key_char(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           (c == '_');
}

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd) {
    if (line == NULL || cmd == NULL) {
        return -1;
    }

    if (len > 0U && line[len - 1U] == '\n') {
        len--;
        if (len > 0U && line[len - 1U] == '\r') {
            len--;
        }
    }

    if (len < 4U || line[0] != 'S' || line[1] != 'E' || line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    size_t i = 4U;
    char key_buf[16] = {0};
    size_t key_len = 0U;

    while (i < len && line[i] != ' ') {
        if (!is_key_char(line[i]) || key_len >= 15U) {
            return -1;
        }
        key_buf[key_len++] = line[i++];
    }

    if (key_len == 0U || i >= len) {
        return -1;
    }

    /* Consume single space between key and value */
    i++;
    if (i >= len) {
        return -1;
    }

    bool negative = false;
    if (line[i] == '-') {
        negative = true;
        i++;
    } else if (line[i] == '+') {
        i++;
    }

    if (i >= len) {
        return -1;
    }

    uint32_t limit = negative ? ((uint32_t)INT32_MAX + 1U) : (uint32_t)INT32_MAX;
    uint32_t acc = 0U;

    for (; i < len; i++) {
        char c = line[i];
        if (c < '0' || c > '9') {
            return -1;
        }
        uint32_t digit = (uint32_t)(c - '0');
        if (acc > (limit - digit) / 10U) {
            return -1;
        }
        acc = acc * 10U + digit;
    }

    int32_t val;
    if (negative) {
        if (acc == (uint32_t)INT32_MAX + 1U) {
            val = INT32_MIN;
        } else {
            val = -(int32_t)acc;
        }
    } else {
        val = (int32_t)acc;
    }

    memcpy(cmd->key, key_buf, sizeof(cmd->key));
    cmd->value = val;
    return 0;
}
