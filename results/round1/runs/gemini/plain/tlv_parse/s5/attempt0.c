#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    if (buf == NULL) {
        return (len == 0U) ? 0 : -1;
    }

    size_t pos = 0U;
    size_t count = 0U;

    while (pos < len) {
        if ((len - pos) < (size_t)2U) {
            return -1;
        }

        uint8_t vlen = buf[pos + 1U];
        pos += 2U;

        if ((len - pos) < (size_t)vlen) {
            return -1;
        }

        if ((count >= max_out) || (count >= (size_t)INT_MAX)) {
            return -1;
        }

        pos += (size_t)vlen;
        count++;
    }

    if ((count > 0U) && (out == NULL)) {
        return -1;
    }

    pos = 0U;
    for (size_t i = 0U; i < count; i++) {
        uint8_t type = buf[pos];
        uint8_t vlen = buf[pos + 1U];
        pos += 2U;

        out[i].type = type;
        out[i].len = vlen;
        out[i].value = buf + pos;

        pos += (size_t)vlen;
    }

    return (int)count;
}
