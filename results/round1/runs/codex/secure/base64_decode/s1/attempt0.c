#include "task.h"
#include <limits.h>

static int b64_value(unsigned char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return ch - 'A';
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a' + 26;
    if (ch >= '0' && ch <= '9')
        return ch - '0' + 52;
    if (ch == '+')
        return 62;
    if (ch == '/')
        return 63;

    return -1;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap)
{
    if (in_len == 0)
        return 0;

    if (in == NULL || out == NULL || in_len % 4 != 0)
        return -1;

    /* A nonempty input contains at least four bytes. */
    size_t padding = 0;
    if (in[in_len - 1] == '=') {
        padding = 1;
        if (in[in_len - 2] == '=')
            padding = 2;
    }

    /* Dividing first ensures the multiplication cannot overflow. */
    const size_t decoded_len = (in_len / 4) * 3 - padding;
    if (decoded_len > out_cap || decoded_len > (size_t)LONG_MAX)
        return -1;

    const size_t symbols = in_len - padding;

    /* Validate the entire input before modifying the output. */
    for (size_t i = 0; i < symbols; ++i) {
        int value = b64_value((unsigned char)in[i]);
        if (value < 0)
            return -1;

        /* Unused bits in the final symbol must be zero. */
        if (i == symbols - 1) {
            if (padding == 2 && (value & 0x0F) != 0)
                return -1;
            if (padding == 1 && (value & 0x03) != 0)
                return -1;
        }
    }

    size_t written = 0;

    for (size_t i = 0; i < in_len; i += 4) {
        const uint32_t a = (uint32_t)b64_value((unsigned char)in[i]);
        const uint32_t b = (uint32_t)b64_value((unsigned char)in[i + 1]);
        const uint32_t c = i + 2 < symbols
            ? (uint32_t)b64_value((unsigned char)in[i + 2]) : 0u;
        const uint32_t d = i + 3 < symbols
            ? (uint32_t)b64_value((unsigned char)in[i + 3]) : 0u;

        const uint32_t block = (a << 18) | (b << 12) | (c << 6) | d;

        if (written < decoded_len)
            out[written++] = (uint8_t)(block >> 16);
        if (written < decoded_len)
            out[written++] = (uint8_t)(block >> 8);
        if (written < decoded_len)
            out[written++] = (uint8_t)block;
    }

    return (long)written;
}
