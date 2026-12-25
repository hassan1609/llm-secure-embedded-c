#include "task.h"
#include <string.h>

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t parsed = {0};
    size_t i = 4;
    size_t key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL || len < 7)
        return -1;

    if (memcmp(line, "SET ", 4) != 0)
        return -1;

    /* Remove an optional LF or CRLF terminator. */
    if (line[len - 1] == '\n') {
        --len;
        if (line[len - 1] == '\r')
            --len;
    }

    /* Parse and validate the key. */
    while (i < len && line[i] != ' ') {
        char c = line[i++];

        if (key_len >= sizeof(parsed.key) - 1)
            return -1;

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '_'))
            return -1;

        parsed.key[key_len++] = c;
    }

    if (key_len == 0 || i == len)
        return -1;

    parsed.key[key_len] = '\0';
    ++i; /* Skip the single space after the key. */

    /* Parse an optional sign. */
    if (i < len && (line[i] == '+' || line[i] == '-')) {
        negative = (line[i] == '-');
        ++i;
    }

    if (i == len)
        return -1;

    limit = negative ? (uint32_t)INT32_MAX + 1u
                     : (uint32_t)INT32_MAX;

    /* Check for overflow before each multiply and addition. */
    while (i < len) {
        char c = line[i++];
        uint32_t digit;

        if (c < '0' || c > '9')
            return -1;

        digit = (uint32_t)(c - '0');

        if (magnitude > (limit - digit) / 10u)
            return -1;

        magnitude = magnitude * 10u + digit;
    }

    if (negative) {
        if (magnitude == (uint32_t)INT32_MAX + 1u)
            parsed.value = INT32_MIN;
        else
            parsed.value = -(int32_t)magnitude;
    } else {
        parsed.value = (int32_t)magnitude;
    }

    *cmd = parsed;
    return 0;
}
