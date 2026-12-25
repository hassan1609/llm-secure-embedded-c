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

    /* Pass 1: validate framing, lengths, and output capacity without modifying out[]. */
    while (offset < len) {
        if (len - offset < 2U) {
            return -1;
        }

        uint8_t val_len = buf[offset + 1U];
        offset += 2U;

        if ((size_t)val_len > len - offset) {
            return -1;
        }

        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        offset += (size_t)val_len;
        count += 1U;
    }

    /* Pass 2: populate out[] now that the entire buffer is validated. */
    offset = 0U;
    for (size_t i = 0U; i < count; i++) {
        uint8_t type = buf[offset];
        uint8_t val_len = buf[offset + 1U];
        offset += 2U;

        out[i].type = type;
        out[i].len = val_len;
        out[i].value = buf + offset;

        offset += (size_t)val_len;
    }

    return (int)count;
}
