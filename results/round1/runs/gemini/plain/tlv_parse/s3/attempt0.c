#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    if (buf == NULL) {
        return (len == 0U) ? 0 : -1;
    }

    size_t offset = 0U;
    size_t count = 0U;

    while (offset < len) {
        size_t rem = len - offset;
        if (rem < 2U) {
            return -1;
        }

        uint8_t type = buf[offset];
        uint8_t vlen = buf[offset + 1U];

        if ((size_t)vlen > rem - 2U) {
            return -1;
        }

        if (count >= max_out || count == (size_t)INT_MAX || out == NULL) {
            return -1;
        }

        out[count].type = type;
        out[count].len = vlen;
        out[count].value = buf + offset + 2U;

        count++;
        offset += (size_t)2U + (size_t)vlen;
    }

    return (int)count;
}
