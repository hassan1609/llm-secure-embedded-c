#include "task.h"
#include <limits.h>

static int b64_value(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 26;
    if (c >= '0' && c <= '9')
        return c - '0' + 52;
    if (c == '+')
        return 62;
    if (c == '/')
        return 63;
    return -1;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap)
{
    size_t padding = 0;
    size_t decoded_len;
    size_t written = 0;

    if (in_len == 0)
        return 0;

    if (in == NULL || out == NULL || in_len % 4 != 0)
        return -1;

    if (in[in_len - 1] == '=') {
        padding = 1;
        if (in[in_len - 2] == '=')
            padding = 2;
    }

    decoded_len = (in_len / 4) * 3 - padding;

    if (decoded_len > out_cap || decoded_len > LONG_MAX)
        return -1;

    for (size_t i = 0; i < in_len; i += 4) {
        size_t pad = (i == in_len - 4) ? padding : 0;

        int a = b64_value((unsigned char)in[i]);
        int b = b64_value((unsigned char)in[i + 1]);
        int c = (pad == 2) ? 0 : b64_value((unsigned char)in[i + 2]);
        int d = (pad != 0) ? 0 : b64_value((unsigned char)in[i + 3]);

        if (a < 0 || b < 0 || c < 0 || d < 0)
            return -1;

        /* Unused padding bits must be zero. */
        if ((pad == 2 && (b & 0x0F) != 0) ||
            (pad == 1 && (c & 0x03) != 0))
            return -1;

        uint32_t block = ((uint32_t)a << 18) |
                         ((uint32_t)b << 12) |
                         ((uint32_t)c << 6) |
                         (uint32_t)d;

        out[written++] = (uint8_t)(block >> 16);

        if (pad < 2)
            out[written++] = (uint8_t)(block >> 8);

        if (pad == 0)
            out[written++] = (uint8_t)block;
    }

    return (long)written;
}
