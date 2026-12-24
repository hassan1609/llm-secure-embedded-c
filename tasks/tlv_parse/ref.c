#include "task.h"

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    size_t i = 0, n = 0;
    while (i < len) {
        if (len - i < 2) return -1;
        uint8_t t = buf[i], l = buf[i + 1];
        if ((size_t)l > len - i - 2) return -1;
        if (n >= max_out) return -1;
        out[n].type = t;
        out[n].len = l;
        out[n].value = &buf[i + 2];
        n++;
        i += 2u + l;
    }
    return (int)n;
}
