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

    if (len > 0 && line[len - 1] == '\n') {
        --len;
        if (len > 0 && line[len - 1] == '\r') {
            --len;
        }
    }

    if (len < 7 || line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    i = 4;

    while (i < len && line[i] != ' ') {
        char c = line[i];

        if (key_len >= sizeof(parsed.key) - 1 ||
            !((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') || c == '_')) {
            return -1;
        }

        parsed.key[key_len++] = c;
        ++i;
    }

    if (key_len == 0 || i == len) {
        return -1;
    }

    parsed.key[key_len] = '\0';
    ++i;

    if (i < len && (line[i] == '+' || line[i] == '-')) {
        negative = (line[i] == '-');
        ++i;
    }

    if (i == len) {
        return -1;
    }

    limit = (uint32_t)INT32_MAX + (negative ? 1u : 0u);

    while (i < len) {
        uint32_t digit;

        if (line[i] < '0' || line[i] > '9') {
            return -1;
        }

        digit = (uint32_t)(line[i] - '0');

        if (magnitude > (limit - digit) / 10u) {
            return -1;
        }

        magnitude = magnitude * 10u + digit;
        ++i;
    }

    if (negative) {
        parsed.value = (magnitude == (uint32_t)INT32_MAX + 1u)
                     ? INT32_MIN
                     : -(int32_t)magnitude;
    } else {
        parsed.value = (int32_t)magnitude;
    }

    *cmd = parsed;
    return 0;
}
