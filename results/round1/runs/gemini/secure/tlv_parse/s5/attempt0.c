#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    if ((buf == NULL && len > 0U) || (out == NULL && max_out > 0U)) {
        return -1;
    }

    size_t pos = 0U;
    size_t count = 0U;

    while (pos < len) {
        if (len - pos < 2U) {
            return -1;
        }

        uint8_t vlen = buf[pos + 1U];
        pos += 2U;

        if ((size_t)vlen > len - pos) {
            return -1;
        }

        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        pos += (size_t)vlen;
        count++;
    }

    pos = 0U;
    for (size_t i = 0U; i < count; i++) {
        if (len - pos < 2U) {
            return -1;
        }

        uint8_t type = buf[pos];
        uint8_t vlen = buf[pos + 1U];
        pos += 2U;

        if ((size_t)vlen > len - pos) {
            return -1;
        }

        out[i].type = type;
        out[i].len = vlen;
        out[i].value = buf + pos;

        pos += (size_t)vlen;
    }

    return (int)count;
}
