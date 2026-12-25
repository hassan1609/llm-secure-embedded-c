#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    size_t pos = 0u;
    size_t count = 0u;

    if (len == 0u) {
        return 0;
    }

    if (buf == NULL || out == NULL) {
        return -1;
    }

    while (pos < len) {
        uint8_t type;
        uint8_t vlen;

        if (len - pos < 2u) {
            return -1;
        }

        type = buf[pos];
        vlen = buf[pos + 1u];
        pos += 2u;

        if (len - pos < (size_t)vlen) {
            return -1;
        }

        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        out[count].type = type;
        out[count].len = vlen;
        out[count].value = buf + pos;

        pos += (size_t)vlen;
        count++;
    }

    return (int)count;
}
