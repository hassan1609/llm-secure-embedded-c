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

    /* Ensure the decoded length is representable as a long. */
    if (out_cap > (size_t)LONG_MAX)
        out_cap = (size_t)LONG_MAX;

    for (size_t i = 0; i < in_len; i += 4) {
        int a = b64_value((unsigned char)in[i]);
        int b = b64_value((unsigned char)in[i + 1]);
        int c = 0;
        int d = 0;
        size_t count = 3;

        if (a < 0 || b < 0)
            return -1;

        if (in[i + 2] == '=') {
            /* Two padding characters require four zero pad bits. */
            if (in_len - i != 4 || in[i + 3] != '=' || (b & 15) != 0)
                return -1;
            count = 1;
        } else {
            c = b64_value((unsigned char)in[i + 2]);
            if (c < 0)
                return -1;

            if (in[i + 3] == '=') {
                /* One padding character requires two zero pad bits. */
                if (in_len - i != 4 || (c & 3) != 0)
                    return -1;
                count = 2;
            } else {
                d = b64_value((unsigned char)in[i + 3]);
                if (d < 0)
                    return -1;
            }
        }

        /* Subtraction avoids overflow in the capacity check. */
        if (count > out_cap - written)
            return -1;

        out[written++] = (uint8_t)((a << 2) | (b >> 4));

        if (count >= 2)
            out[written++] = (uint8_t)(((b & 15) << 4) | (c >> 2));

        if (count == 3)
            out[written++] = (uint8_t)(((c & 3) << 6) | d);
    }

    return (long)written;
}
