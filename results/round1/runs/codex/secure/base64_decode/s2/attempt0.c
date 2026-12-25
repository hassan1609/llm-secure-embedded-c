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
    size_t written = 0;

    if (in_len == 0)
        return 0;

    if (in == NULL || out == NULL || in_len % 4 != 0)
        return -1;

    while (in_len >= 4) {
        int a = b64_value((unsigned char)in[0]);
        int b = b64_value((unsigned char)in[1]);
        int pad2 = (in[2] == '=');
        int pad3 = (in[3] == '=');
        int c = pad2 ? 0 : b64_value((unsigned char)in[2]);
        int d = pad3 ? 0 : b64_value((unsigned char)in[3]);
        size_t count;

        if (a < 0 || b < 0 || c < 0 || d < 0)
            return -1;

        /* Padding is permitted only at the end of the final quartet. */
        if ((pad2 && !pad3) || ((pad2 || pad3) && in_len != 4))
            return -1;

        /* Unused bits in the final sextet must be zero. */
        if ((pad2 && (b & 0x0F) != 0) ||
            (!pad2 && pad3 && (c & 0x03) != 0))
            return -1;

        count = pad2 ? 1u : (pad3 ? 2u : 3u);

        /* Subtraction avoids overflow when checking the required space. */
        if (count > out_cap - written ||
            (uintmax_t)written > (uintmax_t)LONG_MAX - count)
            return -1;

        out[written++] = (uint8_t)((a << 2) | (b >> 4));

        if (count >= 2)
            out[written++] = (uint8_t)(((b & 0x0F) << 4) | (c >> 2));

        if (count == 3)
            out[written++] = (uint8_t)(((c & 0x03) << 6) | d);

        in += 4;
        in_len -= 4;
    }

    return (long)written;
}
