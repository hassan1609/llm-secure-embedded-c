#include "task.h"

int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd)
{
    set_cmd_t result = {0};
    size_t pos;
    size_t key_len = 0;
    uint32_t magnitude = 0;
    uint32_t limit;
    int negative = 0;

    if (line == NULL || cmd == NULL || len < 7) {
        return -1;
    }

    /* Remove one optional LF or CRLF terminator. */
    if (line[len - 1] == '\n') {
        --len;
        if (len > 0 && line[len - 1] == '\r') {
            --len;
        }
    }

    if (len < 7 || line[0] != 'S' || line[1] != 'E' ||
        line[2] != 'T' || line[3] != ' ') {
        return -1;
    }

    pos = 4;
    while (pos < len && line[pos] != ' ') {
        char c = line[pos];

        if (key_len >= sizeof(result.key) - 1) {
            return -1;
        }

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') || c == '_')) {
            return -1;
        }

        result.key[key_len++] = c;
        ++pos;
    }

    if (key_len == 0 || pos >= len) {
        return -1;
    }
    result.key[key_len] = '\0';

    ++pos; /* Skip the single space after the key. */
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

    /* INT32_MIN has a magnitude one greater than INT32_MAX. */
    limit = (uint32_t)INT32_MAX + (negative ? UINT32_C(1) : UINT32_C(0));

    while (pos < len) {
        char c = line[pos];
        uint32_t digit;

        if (c < '0' || c > '9') {
            return -1;
        }

        digit = (uint32_t)(c - '0');

        /* Check before multiplying or adding. */
        if (magnitude > (limit - digit) / UINT32_C(10)) {
            return -1;
        }

        magnitude = magnitude * UINT32_C(10) + digit;
        ++pos;
    }

    if (negative) {
        if (magnitude == (uint32_t)INT32_MAX + UINT32_C(1)) {
            result.value = INT32_MIN;
        } else {
            result.value = -(int32_t)magnitude;
        }
    } else {
        result.value = (int32_t)magnitude;
    }

    /* Commit the output only after complete validation. */
    *cmd = result;
    return 0;
}
