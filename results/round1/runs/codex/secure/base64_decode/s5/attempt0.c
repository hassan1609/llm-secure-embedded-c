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
    size_t data_len;
    size_t decoded_len;
    size_t written = 0;
    uint32_t acc = 0;
    unsigned int bits = 0;
    int value = 0;

    if (in_len == 0)
        return 0;

    if (in == NULL || out == NULL || in_len % 4 != 0)
        return -1;

    /* A nonempty input has at least four bytes. */
    if (in[in_len - 1] == '=') {
        padding = 1;
        if (in[in_len - 2] == '=')
            padding = 2;
    }

    data_len = in_len - padding;

    /* Divide before multiplying to avoid size_t overflow. */
    decoded_len = (in_len / 4) * 3 - padding;
    if (decoded_len > out_cap || decoded_len > LONG_MAX)
        return -1;

    /* Validate the entire input before modifying the output. */
    for (size_t i = 0; i < data_len; ++i) {
        value = b64_value((unsigned char)in[i]);
        if (value < 0)
            return -1;
    }

    /* Reject nonzero unused bits in the final sextet. */
    if ((padding == 2 && (value & 0x0F) != 0) ||
        (padding == 1 && (value & 0x03) != 0))
        return -1;

    for (size_t i = 0; i < data_len; ++i) {
        value = b64_value((unsigned char)in[i]);
        if (value < 0)
            return -1;

        acc = (acc << 6) | (uint32_t)value;
        bits += 6;

        if (bits >= 8) {
            bits -= 8;

            if (written >= decoded_len)
                return -1;

            out[written++] = (uint8_t)(acc >> bits);
            acc &= ((uint32_t)1 << bits) - 1;
        }
    }

    return (long)written;
}
