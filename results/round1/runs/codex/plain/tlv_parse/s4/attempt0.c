#include "task.h"
#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    size_t count = 0;

    if (len != 0 && (buf == NULL || out == NULL)) {
        return -1;
    }

    while (len != 0) {
        if (len < 2 || count >= max_out || count == INT_MAX) {
            return -1;
        }

        uint8_t value_len = buf[1];

        if (value_len > len - 2) {
            return -1;
        }

        out[count].type = buf[0];
        out[count].len = value_len;
        out[count].value = buf + 2;
        ++count;

        size_t record_len = 2u + value_len;
        buf += record_len;
        len -= record_len;
    }

    return (int)count;
}
