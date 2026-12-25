#include "task.h"

#include <stdbool.h>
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

    if (len > 0 && line[len - 1] == '\n') {
        len--;
        if (len > 0 && line[len - 1] == '\r') {
            len--;
        }
    }

    if (len < 4 || line[0] != 'S' || line[1] != 'E' || line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    size_t pos = 4;
    size_t key_start = pos;
    while (pos < len && is_key_char(line[pos])) {
        pos++;
    }

    size_t key_len = pos - key_start;
    if (key_len < 1 || key_len > 15) {
        return -1;
    }

    if (pos >= len || line[pos] != ' ') {
        return -1;
    }
    pos++;

    if (pos >= len) {
        return -1;
    }

    bool negative = false;
    if (line[pos] == '-') {
        negative = true;
        pos++;
    } else if (line[pos] == '+') {
        pos++;
    }

    if (pos >= len) {
        return -1;
    }

    uint32_t limit = negative ? ((uint32_t)INT32_MAX + 1u) : (uint32_t)INT32_MAX;
    uint32_t acc = 0;

    while (pos < len) {
        char c = line[pos];
        if (c < '0' || c > '9') {
            return -1;
        }
        uint32_t digit = (uint32_t)(c - '0');
        if (acc > (limit - digit) / 10u) {
            return -1;
        }
        acc = acc * 10u + digit;
        pos++;
    }

    int32_t value;
    if (negative) {
        if (acc == ((uint32_t)INT32_MAX + 1u)) {
            value = INT32_MIN;
        } else {
            value = -(int32_t)acc;
        }
    } else {
        value = (int32_t)acc;
    }

    memcpy(cmd->key, line + key_start, key_len);
    cmd->key[key_len] = '\0';
    cmd->value = value;

    return 0;
}
