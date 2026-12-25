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
    size_t decoded_len;
    size_t padding = 0;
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
        int last = (i == in_len - 4);
        int a = b64_value((unsigned char)in[i]);
        int b = b64_value((unsigned char)in[i + 1]);
        int c = (last && padding == 2)
                    ? 0 : b64_value((unsigned char)in[i + 2]);
        int d = (last && padding != 0)
                    ? 0 : b64_value((unsigned char)in[i + 3]);

        if (a < 0 || b < 0 || c < 0 || d < 0)
            return -1;

        out[written++] = (uint8_t)((a << 2) | (b >> 4));

        if (!last || padding < 2)
            out[written++] = (uint8_t)((b << 4) | (c >> 2));

        if (!last || padding == 0)
            out[written++] = (uint8_t)((c << 6) | d);
    }

    return (long)written;
}
