#include "task.h"

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t result = {0};
    size_t pos = 0;
    size_t key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL || len < 7u) {
        return -1;
    }

    /* Remove at most one trailing LF or CRLF. */
    if (line[len - 1u] == '\n') {
        --len;
        if (len > 0u && line[len - 1u] == '\r') {
            --len;
        }
    }

    if (len < 7u ||
        line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ') {
        return -1;
    }
    pos = 4u;

    /* Validate and copy the key, reserving space for the NUL. */
    while (pos < len && line[pos] != ' ') {
        unsigned char c = (unsigned char)line[pos];

        if (key_len >= sizeof(result.key) - 1u) {
            return -1;
        }

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '_')) {
            return -1;
        }

        result.key[key_len++] = (char)c;
        ++pos;
    }

    if (key_len == 0u || pos >= len) {
        return -1;
    }
    result.key[key_len] = '\0';
    ++pos; /* Consume the single space after the key. */

    if (pos >= len) {
        return -1;
    }

    if (line[pos] == '-' || line[pos] == '+') {
        negative = (line[pos] == '-');
        ++pos;
    }

    if (pos >= len) {
        return -1;
    }

    limit = negative ? (uint32_t)INT32_MAX + 1u
                     : (uint32_t)INT32_MAX;

    /* Check for overflow before each multiplication and addition. */
    while (pos < len) {
        unsigned char c = (unsigned char)line[pos];
        uint32_t digit;

        if (c < '0' || c > '9') {
            return -1;
        }

        digit = (uint32_t)(c - '0');

        if (magnitude > (limit - digit) / 10u) {
            return -1;
        }

        magnitude = magnitude * 10u + digit;
        ++pos;
    }

    if (negative) {
        result.value = (magnitude == (uint32_t)INT32_MAX + 1u)
                     ? INT32_MIN
                     : -(int32_t)magnitude;
    } else {
        result.value = (int32_t)magnitude;
    }

    /* Commit the output only after the entire line is valid. */
    *cmd = result;
    return 0;
}
