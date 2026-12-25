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

    /* Minimum valid command is "SET <1-char-key> <1-digit-value>" (7 bytes). */
    if (len < 7U) {
        return -1;
    }

    if (line[0] != 'S' || line[1] != 'E' || line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    size_t pos = 4U;
    char key_buf[sizeof(cmd->key)];
    size_t key_len = 0U;

    while (pos < len && line[pos] != ' ') {
        unsigned char ch = (unsigned char)line[pos];
        if (!is_key_char(ch) || key_len >= sizeof(key_buf) - 1U) {
            return -1;
        }
        key_buf[key_len++] = (char)ch;
        pos++;
    }

    if (key_len == 0U || pos >= len || line[pos] != ' ') {
        return -1;
    }
    pos++; /* Consume single space between key and value. */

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

    const uint32_t limit = negative ? ((uint32_t)INT32_MAX + 1U) : (uint32_t)INT32_MAX;
    uint32_t acc = 0U;

    while (pos < len) {
        unsigned char ch = (unsigned char)line[pos];
        if (ch < (unsigned char)'0' || ch > (unsigned char)'9') {
            return -1;
        }
        uint32_t digit = (uint32_t)(ch - (unsigned char)'0');
        if (acc > (limit - digit) / 10U) {
            return -1;
        }
        acc = acc * 10U + digit;
        pos++;
    }

    int32_t value;
    if (negative) {
        if (acc == ((uint32_t)INT32_MAX + 1U)) {
            value = INT32_MIN;
        } else {
            value = -(int32_t)acc;
        }
    } else {
        value = (int32_t)acc;
    }

    memset(cmd->key, 0, sizeof(cmd->key));
    memcpy(cmd->key, key_buf, key_len);
    cmd->value = value;
    return 0;
}
