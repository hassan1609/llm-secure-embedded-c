#include "task.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

static int is_key_char(unsigned char c) {
    return (c >= (unsigned char)'A' && c <= (unsigned char)'Z') ||
           (c >= (unsigned char)'a' && c <= (unsigned char)'z') ||
           (c >= (unsigned char)'0' && c <= (unsigned char)'9') ||
           (c == (unsigned char)'_');
}

static int is_dec_digit(unsigned char c) {
    return (c >= (unsigned char)'0' && c <= (unsigned char)'9');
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

    if (len < 4U || memcmp(line, "SET ", 4U) != 0) {
        return -1;
    }

    size_t pos = 4U;
    size_t key_start = pos;
    const size_t max_key_len = sizeof(cmd->key) - 1U;
    char key_buf[sizeof(cmd->key)];
    memset(key_buf, 0, sizeof(key_buf));

    while (pos < len && line[pos] != ' ') {
        if (!is_key_char((unsigned char)line[pos])) {
            return -1;
        }
        size_t idx = pos - key_start;
        if (idx >= max_key_len) {
            return -1;
        }
        key_buf[idx] = line[pos];
        pos++;
    }

    size_t key_len = pos - key_start;
    if (key_len == 0U || pos >= len || line[pos] != ' ') {
        return -1;
    }
    pos++;

    if (pos >= len) {
        return -1;
    }

    int negative = 0;
    if (line[pos] == '-') {
        negative = 1;
        pos++;
    } else if (line[pos] == '+') {
        pos++;
    }

    if (pos >= len) {
        return -1;
    }

    uint32_t limit = (uint32_t)INT32_MAX + (negative ? 1U : 0U);
    uint32_t acc = 0U;

    while (pos < len) {
        unsigned char c = (unsigned char)line[pos];
        if (!is_dec_digit(c)) {
            return -1;
        }
        uint32_t digit = (uint32_t)(c - (unsigned char)'0');
        if (acc > (limit - digit) / 10U) {
            return -1;
        }
        acc = acc * 10U + digit;
        pos++;
    }

    int32_t value;
    if (negative) {
        if (acc == (uint32_t)INT32_MAX + 1U) {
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
