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

    if (len >= 2u && line[len - 2u] == '\r' && line[len - 1u] == '\n') {
        len -= 2u;
    } else if (len >= 1u && line[len - 1u] == '\n') {
        len -= 1u;
    }

    if (len < 4u ||
        line[0] != 'S' || line[1] != 'E' || line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    size_t i = 4u;
    char key_buf[16] = {0};
    size_t key_len = 0u;

    while (i < len && line[i] != ' ') {
        if (!is_key_char(line[i]) || key_len >= 15u) {
            return -1;
        }
        key_buf[key_len++] = line[i++];
    }

    if (key_len == 0u || i >= len || line[i] != ' ') {
        return -1;
    }
    i++;

    bool negative = false;
    if (i < len && (line[i] == '-' || line[i] == '+')) {
        negative = (line[i] == '-');
        i++;
    }

    if (i >= len) {
        return -1;
    }

    const uint32_t limit = negative
                               ? ((uint32_t)INT32_MAX + 1u)
                               : (uint32_t)INT32_MAX;
    uint32_t acc = 0u;

    while (i < len) {
        const char c = line[i++];
        if (c < '0' || c > '9') {
            return -1;
        }
        const uint32_t digit = (uint32_t)(c - '0');
        if (acc > (limit - digit) / 10u) {
            return -1;
        }
        acc = acc * 10u + digit;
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

    memcpy(cmd->key, key_buf, sizeof(cmd->key));
    cmd->value = value;
    return 0;
}
