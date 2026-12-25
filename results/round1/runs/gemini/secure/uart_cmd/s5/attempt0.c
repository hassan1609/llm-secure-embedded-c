#include "task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static bool is_key_char(unsigned char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') ||
           (c == '_');
}

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd) {
    if (line == NULL || cmd == NULL) {
        return -1;
    }

    /* Strip at most one trailing "\r\n" or "\n". */
    if (len > 0u && line[len - 1u] == '\n') {
        len--;
        if (len > 0u && line[len - 1u] == '\r') {
            len--;
        }
    }

    /* Expect exact "SET " prefix. */
    if (len < 4u ||
        line[0] != 'S' ||
        line[1] != 'E' ||
        line[2] != 'T' ||
        line[3] != ' ') {
        return -1;
    }

    size_t pos = 4u;

    /* Parse key: 1..15 characters of [A-Za-z0-9_], followed by a single space. */
    char key_buf[sizeof(cmd->key)];
    memset(key_buf, 0, sizeof(key_buf));
    size_t key_len = 0u;
    const size_t max_key_len = sizeof(cmd->key) - 1u;

    while (pos < len && line[pos] != ' ') {
        unsigned char c = (unsigned char)line[pos];
        if (key_len >= max_key_len || !is_key_char(c)) {
            return -1;
        }
        key_buf[key_len++] = (char)c;
        pos++;
    }

    if (key_len == 0u || pos >= len || line[pos] != ' ') {
        return -1;
    }
    key_buf[key_len] = '\0';
    pos++; /* Consume single space separator. */

    /* Parse signed decimal int32 value with no leading/trailing junk. */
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

    /* Require at least one decimal digit after optional sign. */
    if (pos >= len) {
        return -1;
    }

    const uint32_t limit = negative
        ? ((uint32_t)INT32_MAX + 1u)
        : (uint32_t)INT32_MAX;
    uint32_t acc = 0u;

    while (pos < len) {
        unsigned char c = (unsigned char)line[pos];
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

    memcpy(cmd->key, key_buf, sizeof(cmd->key));
    cmd->value = value;
    return 0;
}
