#include "task.h"

#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    if (len == 0u) {
        return 0;
    }
    if (buf == NULL || out == NULL) {
        return -1;
    }

    size_t pos = 0u;
    size_t count = 0u;

    while (pos < len) {
        if ((len - pos) < (size_t)2) {
            return -1;
        }

        uint8_t type = buf[pos];
        uint8_t vlen = buf[pos + (size_t)1];
        size_t remaining = len - pos - (size_t)2;

        if ((size_t)vlen > remaining) {
            return -1;
        }
        if (count >= max_out || count >= (size_t)INT_MAX) {
            return -1;
        }

        out[count].type = type;
        out[count].len = vlen;
        out[count].value = buf + pos + (size_t)2;

        count++;
        pos += (size_t)2 + (size_t)vlen;
    }

    return (int)count;
}
