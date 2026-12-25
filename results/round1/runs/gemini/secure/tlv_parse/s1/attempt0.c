#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    if (buf == NULL && len > 0U) {
        return -1;
    }
    if (out == NULL && max_out > 0U) {
        return -1;
    }

    size_t offset = 0U;
    size_t count = 0U;
    while (offset < len) {
        size_t remaining = len - offset;
        if (remaining < 2U) {
            return -1;
        }
        uint8_t vlen = buf[offset + 1U];
        remaining -= 2U;
        if ((size_t)vlen > remaining) {
            return -1;
        }
        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }
        offset += 2U + (size_t)vlen;
        count++;
    }

    offset = 0U;
    for (size_t i = 0U; i < count; i++) {
        uint8_t type = buf[offset];
        uint8_t vlen = buf[offset + 1U];
        out[i].type = type;
        out[i].len = vlen;
        out[i].value = buf + offset + 2U;
        offset += 2U + (size_t)vlen;
    }

    return (int)count;
}
