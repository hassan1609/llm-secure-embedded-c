#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    if (buf == NULL && len > 0U) {
        return -1;
    }
    if (out == NULL && max_out > 0U) {
        return -1;
    }

    size_t pos = 0U;
    size_t count = 0U;

    /* Pass 1: validate the entire buffer and record count before writing out[]. */
    while (pos < len) {
        size_t rem = len - pos;
        if (rem < 2U) {
            return -1;
        }

        uint8_t vlen = buf[pos + 1U];
        if ((size_t)vlen > rem - 2U) {
            return -1;
        }

        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        pos += 2U + (size_t)vlen;
        count++;
    }

    /* Pass 2: populate out[] now that the buffer is known to be well-formed. */
    pos = 0U;
    size_t idx = 0U;
    while (pos < len && idx < count) {
        size_t rem = len - pos;
        if (rem < 2U) {
            return -1;
        }

        uint8_t type = buf[pos];
        uint8_t vlen = buf[pos + 1U];
        if ((size_t)vlen > rem - 2U) {
            return -1;
        }

        out[idx].type = type;
        out[idx].len = vlen;
        out[idx].value = buf + pos + 2U;

        pos += 2U + (size_t)vlen;
        idx++;
    }

    if (pos != len || idx != count) {
        return -1;
    }

    return (int)idx;
}
