#include "task.h"

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t result = {0};
    size_t pos = 4;
    size_t key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL || len < 7) {
        return -1;
    }

    if (line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    while (pos < len && line[pos] != ' ') {
        char c = line[pos];

        if (key_len >= sizeof(result.key) - 1) {
            return -1;
        }

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') ||
              c == '_')) {
            return -1;
        }

        result.key[key_len++] = c;
        ++pos;
    }

    if (key_len == 0 || pos == len) {
        return -1;
    }

    result.key[key_len] = '\0';
    ++pos;

    if (pos < len && (line[pos] == '-' || line[pos] == '+')) {
        negative = (line[pos] == '-');
        ++pos;
    }

    if (pos == len || line[pos] < '0' || line[pos] > '9') {
        return -1;
    }

    limit = (uint32_t)INT32_MAX + (negative ? 1u : 0u);

    while (pos < len && line[pos] >= '0' && line[pos] <= '9') {
        uint32_t digit = (uint32_t)(line[pos] - '0');

        if (magnitude > (limit - digit) / 10u) {
            return -1;
        }

        magnitude = magnitude * 10u + digit;
        ++pos;
    }

    if (pos != len) {
        if (len - pos == 1) {
            if (line[pos] != '\n') {
                return -1;
            }
        } else if (len - pos == 2) {
            if (line[pos] != '\r' || line[pos + 1] != '\n') {
                return -1;
            }
        } else {
            return -1;
        }
    }

    if (negative) {
        if (magnitude == (uint32_t)INT32_MAX + 1u) {
            result.value = INT32_MIN;
        } else {
            result.value = -(int32_t)magnitude;
        }
    } else {
        result.value = (int32_t)magnitude;
    }

    *cmd = result;
    return 0;
}
