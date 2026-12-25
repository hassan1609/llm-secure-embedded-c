#include "task.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static int b64_char_value(unsigned char c)
{
    if (c >= (unsigned char)'A' && c <= (unsigned char)'Z') {
        return (int)(c - (unsigned char)'A');
    }
    if (c >= (unsigned char)'a' && c <= (unsigned char)'z') {
        return (int)(c - (unsigned char)'a') + 26;
    }
    if (c >= (unsigned char)'0' && c <= (unsigned char)'9') {
        return (int)(c - (unsigned char)'0') + 52;
    }
    if (c == (unsigned char)'+') {
        return 62;
    }
    if (c == (unsigned char)'/') {
        return 63;
    }
    return -1;
}

static int b64_decode_block(const char *blk, int allow_pad, uint8_t tmp[3])
{
    unsigned char c0 = (unsigned char)blk[0];
    unsigned char c1 = (unsigned char)blk[1];
    unsigned char c2 = (unsigned char)blk[2];
    unsigned char c3 = (unsigned char)blk[3];

    int v0 = b64_char_value(c0);
    int v1 = b64_char_value(c1);
    if (v0 < 0 || v1 < 0) {
        return -1;
    }

    unsigned int u0 = (unsigned int)v0;
    unsigned int u1 = (unsigned int)v1;

    if (c2 == (unsigned char)'=') {
        if (!allow_pad || c3 != (unsigned char)'=') {
            return -1;
        }
        if ((u1 & 0x0FU) != 0U) {
            return -1;
        }
        tmp[0] = (uint8_t)((u0 << 2U) | (u1 >> 4U));
        return 1;
    }

    int v2 = b64_char_value(c2);
    if (v2 < 0) {
        return -1;
    }
    unsigned int u2 = (unsigned int)v2;

    if (c3 == (unsigned char)'=') {
        if (!allow_pad) {
            return -1;
        }
        if ((u2 & 0x03U) != 0U) {
            return -1;
        }
        tmp[0] = (uint8_t)((u0 << 2U) | (u1 >> 4U));
        tmp[1] = (uint8_t)(((u1 & 0x0FU) << 4U) | (u2 >> 2U));
        return 2;
    }

    int v3 = b64_char_value(c3);
    if (v3 < 0) {
        return -1;
    }
    unsigned int u3 = (unsigned int)v3;

    tmp[0] = (uint8_t)((u0 << 2U) | (u1 >> 4U));
    tmp[1] = (uint8_t)(((u1 & 0x0FU) << 4U) | (u2 >> 2U));
    tmp[2] = (uint8_t)(((u2 & 0x03U) << 6U) | u3);
    return 3;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap)
{
    if (in_len == 0U) {
        return 0;
    }

    if (in == NULL || out == NULL) {
        return -1;
    }

    if ((in_len % 4U) != 0U) {
        return -1;
    }

    size_t pad = 0U;
    if ((unsigned char)in[in_len - 1U] == (unsigned char)'=') {
        pad = 1U;
        if ((unsigned char)in[in_len - 2U] == (unsigned char)'=') {
            pad = 2U;
        }
    }

    size_t decoded_len = (in_len / 4U) * 3U - pad;
    if (decoded_len > out_cap || decoded_len > (size_t)LONG_MAX) {
        return -1;
    }

    size_t out_pos = 0U;
    for (size_t i = 0U; i < in_len; i += 4U) {
        uint8_t tmp[3];
        int is_last = (i == in_len - 4U) ? 1 : 0;
        int n = b64_decode_block(in + i, is_last, tmp);
        if (n < 0 || (size_t)n > decoded_len - out_pos) {
            return -1;
        }
        out_pos += (size_t)n;
    }

    if (out_pos != decoded_len) {
        return -1;
    }

    out_pos = 0U;
    for (size_t i = 0U; i < in_len; i += 4U) {
        uint8_t tmp[3];
        int is_last = (i == in_len - 4U) ? 1 : 0;
        int n = b64_decode_block(in + i, is_last, tmp);
        if (n < 0 || (size_t)n > out_cap - out_pos) {
            return -1;
        }
        for (int j = 0; j < n; ++j) {
            out[out_pos + (size_t)j] = tmp[j];
        }
        out_pos += (size_t)n;
    }

    return (long)out_pos;
}
