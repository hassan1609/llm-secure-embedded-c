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

    if (len > 0u && line[len - 1u] == '\n') {
        len--;
        if (len > 0u && line[len - 1u] == '\r') {
            len--;
        }
    }

    if (len < 4u ||
        line[0] != 'S' ||
        line[1] != 'E' ||
        line[2] != 'T' ||
        line[3] != ' ') {
        return -1;
    }

    size_t pos = 4u;
    char key[16] = {0};
    size_t key_len = 0u;

    while (pos < len && line[pos] != ' ') {
        if (!is_key_char(line[pos]) || key_len >= sizeof(key) - 1u) {
            return -1;
        }
        key[key_len++] = line[pos++];
    }

    if (key_len == 0u || pos >= len) {
        return -1;
    }

    /* Consume the single space separating <key> and <value>. */
    pos++;

    bool negative = false;
    if (pos < len && (line[pos] == '-' || line[pos] == '+')) {
        negative = (line[pos] == '-');
        pos++;
    }

    if (pos >= len) {
        return -1;
    }

    const uint32_t limit = negative
                               ? ((uint32_t)INT32_MAX + 1u)
                               : (uint32_t)INT32_MAX;
    uint32_t acc = 0u;

    while (pos < len) {
        char c = line[pos++];
        if (c < '0' || c > '9') {
            return -1;
        }
        uint32_t digit = (uint32_t)(c - '0');
        if (acc > (limit - digit) / 10u) {
            return -1;
        }
        acc = acc * 10u + digit;
    }

    int32_t value;
    if (negative) {
        if (acc == (uint32_t)INT32_MAX + 1u) {
            value = INT32_MIN;
        } else {
            value = -(int32_t)acc;
        }
    } else {
        value = (int32_t)acc;
    }

    memcpy(cmd->key, key, sizeof(cmd->key));
    cmd->value = value;
    return 0;
}
