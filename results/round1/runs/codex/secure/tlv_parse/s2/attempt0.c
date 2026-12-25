#include "task.h"
#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    size_t pos = 0;
    size_t count = 0;

    if (len != 0 && (buf == NULL || out == NULL)) {
        return -1;
    }

    while (pos < len) {
        uint8_t type;
        uint8_t value_len;

        if (len - pos < 2 || count >= max_out ||
            count >= INT_MAX || count >= SIZE_MAX / sizeof(*out)) {
            return -1;
        }

        type = buf[pos];
        value_len = buf[pos + 1];
        pos += 2;

        if ((size_t)value_len > len - pos) {
            return -1;
        }

        out[count].type = type;
        out[count].len = value_len;
        out[count].value = buf + pos;

        pos += value_len;
        ++count;
    }

    return (int)count;
}
