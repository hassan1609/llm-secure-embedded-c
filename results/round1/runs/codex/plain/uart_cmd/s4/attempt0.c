#include "task.h"

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t result = {0};
    size_t i, key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL)
        return -1;

    if (len > 0 && line[len - 1] == '\n') {
        --len;
        if (len > 0 && line[len - 1] == '\r')
            --len;
    }

    if (len < 7 || line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ')
        return -1;

    i = 4;

    while (i < len && line[i] != ' ') {
        char c = line[i];

        if (key_len >= sizeof(result.key) - 1)
            return -1;

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '_'))
            return -1;

        result.key[key_len++] = c;
        ++i;
    }

    if (key_len == 0 || i == len)
        return -1;

    result.key[key_len] = '\0';
    ++i;

    if (i == len)
        return -1;

    if (line[i] == '+' || line[i] == '-') {
        negative = (line[i] == '-');
        ++i;
    }

    if (i == len)
        return -1;

    limit = negative ? (uint32_t)INT32_MAX + 1u : (uint32_t)INT32_MAX;

    for (; i < len; ++i) {
        uint32_t digit;

        if (line[i] < '0' || line[i] > '9')
            return -1;

        digit = (uint32_t)(line[i] - '0');

        if (magnitude > (limit - digit) / 10u)
            return -1;

        magnitude = magnitude * 10u + digit;
    }

    if (negative) {
        result.value = (magnitude == (uint32_t)INT32_MAX + 1u)
                     ? INT32_MIN
                     : -(int32_t)magnitude;
    } else {
        result.value = (int32_t)magnitude;
    }

    *cmd = result;
    return 0;
}
