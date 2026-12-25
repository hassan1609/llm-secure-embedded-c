#include "task.h"
#include <limits.h>

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out)
{
    size_t count = 0;

    if (len == 0) {
        return 0;
    }

    if (buf == NULL || out == NULL) {
        return -1;
    }

    while (len != 0) {
        if (len < 2 || count >= max_out || count >= INT_MAX ||
            count >= SIZE_MAX / sizeof(*out)) {
            return -1;
        }

        const uint8_t type = buf[0];
        const uint8_t value_len = buf[1];

        buf += 2;
        len -= 2;

        if ((size_t)value_len > len) {
            return -1;
        }

        out[count].type = type;
        out[count].len = value_len;
        out[count].value = buf;
        ++count;

        buf += value_len;
        len -= value_len;
    }

    return (int)count;
}
