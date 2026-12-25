#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    if (len == 0U) {
        return 0;
    }

    if (buf == NULL || out == NULL) {
        return -1;
    }

    size_t pos = 0U;
    size_t count = 0U;

    while (pos < len) {
        if (len - pos < 2U) {
            return -1;
        }

        const uint8_t type = buf[pos];
        const uint8_t rec_len = buf[pos + 1U];
        pos += 2U;

        if ((size_t)rec_len > len - pos) {
            return -1;
        }

        if (count >= max_out || count == (size_t)INT_MAX) {
            return -1;
        }

        out[count].type = type;
        out[count].len = rec_len;
        out[count].value = buf + pos;
        count++;

        pos += (size_t)rec_len;
    }

    return (int)count;
}
