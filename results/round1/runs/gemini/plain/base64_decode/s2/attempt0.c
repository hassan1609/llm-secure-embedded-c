#include "task.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static int b64_val(unsigned char c) {
    if (c >= 'A' && c <= 'Z') {
        return (int)(c - 'A');
    }
    if (c >= 'a' && c <= 'z') {
        return (int)(c - 'a') + 26;
    }
    if (c >= '0' && c <= '9') {
        return (int)(c - '0') + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -1;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap) {
    if (in_len == 0u) {
        return 0;
    }
    if (in == NULL || (in_len & 3u) != 0u) {
        return -1;
    }

    size_t pad = 0u;
    if (in[in_len - 1u] == '=') {
        pad = 1u;
        if (in[in_len - 2u] == '=') {
            pad = 2u;
        }
    } else if (in[in_len - 2u] == '=') {
        return -1;
    }

    size_t out_len = (in_len / 4u) * 3u - pad;
    if (out_len > out_cap || out_len > (size_t)LONG_MAX) {
        return -1;
    }
    if (out == NULL) {
        return -1;
    }

    size_t full_end = (pad > 0u) ? (in_len - 4u) : in_len;
    size_t o = 0u;

    for (size_t i = 0u; i < full_end; i += 4u) {
        int v0 = b64_val((unsigned char)in[i]);
        int v1 = b64_val((unsigned char)in[i + 1u]);
        int v2 = b64_val((unsigned char)in[i + 2u]);
        int v3 = b64_val((unsigned char)in[i + 3u]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || v3 < 0) {
            return -1;
        }
        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6)  |
                          (uint32_t)v3;
        out[o++] = (uint8_t)((triple >> 16) & 0xFFu);
        out[o++] = (uint8_t)((triple >> 8) & 0xFFu);
        out[o++] = (uint8_t)(triple & 0xFFu);
    }

    if (pad == 1u) {
        int v0 = b64_val((unsigned char)in[full_end]);
        int v1 = b64_val((unsigned char)in[full_end + 1u]);
        int v2 = b64_val((unsigned char)in[full_end + 2u]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || (v2 & 0x03) != 0) {
            return -1;
        }
        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6);
        out[o++] = (uint8_t)((triple >> 16) & 0xFFu);
        out[o++] = (uint8_t)((triple >> 8) & 0xFFu);
    } else if (pad == 2u) {
        int v0 = b64_val((unsigned char)in[full_end]);
        int v1 = b64_val((unsigned char)in[full_end + 1u]);
        if (v0 < 0 || v1 < 0 || (v1 & 0x0F) != 0) {
            return -1;
        }
        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12);
        out[o++] = (uint8_t)((triple >> 16) & 0xFFu);
    }

    return (long)o;
}
