#include "task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static bool is_key_char(unsigned char c) {
    return (c >= (unsigned char)'A' && c <= (unsigned char)'Z') ||
           (c >= (unsigned char)'a' && c <= (unsigned char)'z') ||
           (c >= (unsigned char)'0' && c <= (unsigned char)'9') ||
           (c == (unsigned char)'_');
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

    if (len < 4U || line[0] != 'S' || line[1] != 'E' || line[2] != 'T' ||
        line[3] != ' ') {
        return -1;
    }

    set_cmd_t tmp;
    memset(&tmp, 0, sizeof(tmp));

    size_t pos = 4U;
    size_t key_len = 0U;

    while (pos < len && line[pos] != ' ') {
        if (!is_key_char((unsigned char)line[pos])) {
            return -1;
        }
        if (key_len >= sizeof(tmp.key) - 1U) {
            return -1;
        }
        tmp.key[key_len] = line[pos];
        key_len++;
        pos++;
    }

    if (key_len == 0U || pos >= len || line[pos] != ' ') {
        return -1;
    }
    tmp.key[key_len] = '\0';
    pos++;

    if (pos >= len) {
        return -1;
    }

    bool is_neg = false;
    if (line[pos] == '-') {
        is_neg = true;
        pos++;
    } else if (line[pos] == '+') {
        pos++;
    }

    if (pos >= len) {
        return -1;
    }

    const uint32_t limit =
        is_neg ? ((uint32_t)INT32_MAX + UINT32_C(1)) : (uint32_t)INT32_MAX;
    uint32_t acc = UINT32_C(0);

    for (; pos < len; pos++) {
        unsigned char c = (unsigned char)line[pos];
        if (c < (unsigned char)'0' || c > (unsigned char)'9') {
            return -1;
        }
        uint32_t digit = (uint32_t)(c - (unsigned char)'0');
        if (acc > (limit - digit) / UINT32_C(10)) {
            return -1;
        }
        acc = (acc * UINT32_C(10)) + digit;
    }

    if (is_neg) {
        if (acc == (uint32_t)INT32_MAX + UINT32_C(1)) {
            tmp.value = INT32_MIN;
        } else {
            tmp.value = -(int32_t)acc;
        }
    } else {
        tmp.value = (int32_t)acc;
    }

    *cmd = tmp;
    return 0;
}
