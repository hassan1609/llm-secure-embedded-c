#include "task.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    if (buf == NULL && len != 0U) {
        return -1;
    }
    if (out == NULL && max_out != 0U) {
        return -1;
    }
    if (len == 0U) {
        return 0;
    }
    if (max_out == 0U) {
        return -1;
    }

    /* Pass 1: validate framing, lengths, and record count before modifying out[]. */
    size_t pos = 0U;
    size_t count = 0U;
    while (pos < len) {
        size_t rem = len - pos;
        if (rem < 2U) {
            return -1;
        }

        uint8_t val_len = buf[pos + 1U];
        if ((size_t)val_len > rem - 2U) {
            return -1;
        }

        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        pos += 2U + (size_t)val_len;
        count++;
    }

    /* Pass 2: populate out[] now that the entire buffer is verified. */
    pos = 0U;
    for (size_t i = 0U; i < count; i++) {
        uint8_t type = buf[pos];
        uint8_t val_len = buf[pos + 1U];

        out[i].type = type;
        out[i].len = val_len;
        out[i].value = buf + pos + 2U;

        pos += 2U + (size_t)val_len;
    }

    return (int)count;
}
