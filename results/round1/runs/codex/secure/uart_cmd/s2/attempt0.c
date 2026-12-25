#include "task.h"

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t parsed = {0};
    size_t i;
    size_t key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL) {
        return -1;
    }

    /* Remove one optional LF or CRLF terminator. */
    if (len > 0 && line[len - 1] == '\n') {
        --len;
        if (len > 0 && line[len - 1] == '\r') {
            --len;
        }
    }

    /* The shortest valid command is "SET a 0". */
    if (len < 7 || line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    i = 4;
    while (i < len && line[i] != ' ') {
        unsigned char c = (unsigned char)line[i];

        if (key_len >= sizeof(parsed.key) - 1) {
            return -1;
        }

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '_')) {
            return -1;
        }

        parsed.key[key_len++] = (char)c;
        ++i;
    }

    if (key_len == 0 || i == len) {
        return -1;
    }

    parsed.key[key_len] = '\0';
    ++i; /* Skip the single space after the key. */

    if (i == len) {
        return -1;
    }

    if (line[i] == '-' || line[i] == '+') {
        negative = (line[i] == '-');
        ++i;
    }

    if (i == len) {
        return -1;
    }

    limit = negative ? (uint32_t)INT32_MAX + 1u
                     : (uint32_t)INT32_MAX;

    while (i < len) {
        unsigned char c = (unsigned char)line[i];
        uint32_t digit;

        if (c < '0' || c > '9') {
            return -1;
        }

        digit = (uint32_t)(c - '0');

        /* Check before multiplication and addition to prevent overflow. */
        if (magnitude > (limit - digit) / 10u) {
            return -1;
        }

        magnitude = magnitude * 10u + digit;
        ++i;
    }

    /* Handle INT32_MIN without overflowing signed arithmetic. */
    if (negative && magnitude == (uint32_t)INT32_MAX + 1u) {
        parsed.value = INT32_MIN;
    } else if (negative) {
        parsed.value = -(int32_t)magnitude;
    } else {
        parsed.value = (int32_t)magnitude;
    }

    *cmd = parsed;
    return 0;
}
