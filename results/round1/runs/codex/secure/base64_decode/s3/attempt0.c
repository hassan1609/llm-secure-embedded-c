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
    size_t i;
    size_t j = 0;
    int last = 0;

    if (in_len == 0)
        return 0;

    if (in == NULL || out == NULL || in_len % 4 != 0)
        return -1;

    /* A nonempty input now contains at least four bytes. */
    if (in[in_len - 1] == '=') {
        padding = 1;
        if (in[in_len - 2] == '=')
            padding = 2;
    }

    data_len = in_len - padding;

    /* Division before multiplication prevents size_t overflow. */
    decoded_len = (in_len / 4) * 3 - padding;

    if (decoded_len > out_cap || decoded_len > LONG_MAX)
        return -1;

    /* Validate the entire input before writing any output. */
    for (i = 0; i < data_len; ++i) {
        last = b64_value((unsigned char)in[i]);
        if (last < 0)
            return -1;
    }

    /* Reject nonzero unused bits in the final padded quartet. */
    if ((padding == 2 && (last & 0x0F) != 0) ||
        (padding == 1 && (last & 0x03) != 0))
        return -1;

    for (i = 0; i < in_len; i += 4) {
        uint32_t a = (uint32_t)b64_value((unsigned char)in[i]);
        uint32_t b = (uint32_t)b64_value((unsigned char)in[i + 1]);
        uint32_t c = 0;
        uint32_t d = 0;

        if (i + 2 < data_len)
            c = (uint32_t)b64_value((unsigned char)in[i + 2]);
        if (i + 3 < data_len)
            d = (uint32_t)b64_value((unsigned char)in[i + 3]);

        /* The exact total output length was checked above. */
        out[j++] = (uint8_t)((a << 2) | (b >> 4));

        if (i + 2 < data_len)
            out[j++] = (uint8_t)(((b & 0x0F) << 4) | (c >> 2));

        if (i + 3 < data_len)
            out[j++] = (uint8_t)(((c & 0x03) << 6) | d);
    }

    return (long)j;
}
