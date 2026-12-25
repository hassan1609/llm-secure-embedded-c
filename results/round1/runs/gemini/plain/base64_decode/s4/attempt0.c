#include "task.h"

#include <limits.h>

static uint8_t b64_val(unsigned char c) {
    if (c >= (unsigned char)'A' && c <= (unsigned char)'Z') {
        return (uint8_t)(c - (unsigned char)'A');
    }
    if (c >= (unsigned char)'a' && c <= (unsigned char)'z') {
        return (uint8_t)((unsigned int)(c - (unsigned char)'a') + 26u);
    }
    if (c >= (unsigned char)'0' && c <= (unsigned char)'9') {
        return (uint8_t)((unsigned int)(c - (unsigned char)'0') + 52u);
    }
    if (c == (unsigned char)'+') {
        return 62u;
    }
    if (c == (unsigned char)'/') {
        return 63u;
    }
    return 0xFFu;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap) {
    if (in_len == 0u) {
        return 0;
    }
    if (in == NULL || (in_len % 4u) != 0u) {
        return -1;
    }

    size_t pad = 0u;
    if (in[in_len - 1u] == '=') {
        pad = (in[in_len - 2u] == '=') ? 2u : 1u;
    }

    size_t num_blocks = in_len / 4u;
    size_t out_len = num_blocks * 3u - pad;
    if (out_len > out_cap || out_len > (size_t)LONG_MAX || out == NULL) {
        return -1;
    }

    size_t full_blocks = (pad == 0u) ? num_blocks : (num_blocks - 1u);
    size_t i = 0u;
    size_t o = 0u;

    for (size_t b = 0u; b < full_blocks; ++b) {
        uint8_t v0 = b64_val((unsigned char)in[i]);
        uint8_t v1 = b64_val((unsigned char)in[i + 1u]);
        uint8_t v2 = b64_val((unsigned char)in[i + 2u]);
        uint8_t v3 = b64_val((unsigned char)in[i + 3u]);
        if ((((unsigned int)v0 | (unsigned int)v1 |
              (unsigned int)v2 | (unsigned int)v3) & 0x80u) != 0u) {
            return -1;
        }

        uint32_t triple = ((uint32_t)v0 << 18) | ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6)  |  (uint32_t)v3;
        out[o]      = (uint8_t)(triple >> 16);
        out[o + 1u] = (uint8_t)(triple >> 8);
        out[o + 2u] = (uint8_t)triple;

        i += 4u;
        o += 3u;
    }

    if (pad == 1u) {
        uint8_t v0 = b64_val((unsigned char)in[i]);
        uint8_t v1 = b64_val((unsigned char)in[i + 1u]);
        uint8_t v2 = b64_val((unsigned char)in[i + 2u]);
        if (((((unsigned int)v0 | (unsigned int)v1 | (unsigned int)v2) & 0x80u) != 0u) ||
            ((v2 & 0x03u) != 0u)) {
            return -1;
        }

        uint32_t pair = ((uint32_t)v0 << 12) | ((uint32_t)v1 << 6) | (uint32_t)v2;
        out[o]      = (uint8_t)(pair >> 10);
        out[o + 1u] = (uint8_t)(pair >> 2);
    } else if (pad == 2u) {
        uint8_t v0 = b64_val((unsigned char)in[i]);
        uint8_t v1 = b64_val((unsigned char)in[i + 1u]);
        if (((((unsigned int)v0 | (unsigned int)v1) & 0x80u) != 0u) ||
            ((v1 & 0x0Fu) != 0u)) {
            return -1;
        }

        out[o] = (uint8_t)(((uint32_t)v0 << 2) | ((uint32_t)v1 >> 4));
    }

    return (long)out_len;
}
