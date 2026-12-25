#include "task.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static int b64_char_value(unsigned char c) {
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

static int b64_validate(const char *in, size_t groups) {
    for (size_t g = 0u; g < groups; g++) {
        size_t i = g * 4u;
        unsigned char c0 = (unsigned char)in[i];
        unsigned char c1 = (unsigned char)in[i + 1u];
        unsigned char c2 = (unsigned char)in[i + 2u];
        unsigned char c3 = (unsigned char)in[i + 3u];

        int v0 = b64_char_value(c0);
        int v1 = b64_char_value(c1);
        if (v0 < 0 || v1 < 0) {
            return -1;
        }

        if (g + 1u == groups && c3 == (unsigned char)'=') {
            if (c2 == (unsigned char)'=') {
                if ((v1 & 0x0F) != 0) {
                    return -1;
                }
            } else {
                int v2 = b64_char_value(c2);
                if (v2 < 0 || (v2 & 0x03) != 0) {
                    return -1;
                }
            }
        } else {
            int v2 = b64_char_value(c2);
            int v3 = b64_char_value(c3);
            if (v2 < 0 || v3 < 0) {
                return -1;
            }
        }
    }
    return 0;
}

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap) {
    if (in_len == 0u) {
        return 0L;
    }
    if (in == NULL || out == NULL) {
        return -1L;
    }
    if ((in_len % 4u) != 0u) {
        return -1L;
    }

    size_t groups = in_len / 4u;
    size_t max_out_len = groups * 3u;
    size_t min_out_len = max_out_len - 2u;
    if (min_out_len > out_cap || min_out_len > (size_t)LONG_MAX) {
        return -1L;
    }

    size_t pad = 0u;
    if ((unsigned char)in[in_len - 1u] == (unsigned char)'=') {
        pad = ((unsigned char)in[in_len - 2u] == (unsigned char)'=') ? 2u : 1u;
    }

    size_t out_len = max_out_len - pad;
    if (out_len > out_cap || out_len > (size_t)LONG_MAX) {
        return -1L;
    }

    if (b64_validate(in, groups) != 0) {
        return -1L;
    }

    size_t out_pos = 0u;
    for (size_t g = 0u; g < groups; g++) {
        size_t i = g * 4u;
        uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[i]);
        uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[i + 1u]);
        unsigned char c2 = (unsigned char)in[i + 2u];
        unsigned char c3 = (unsigned char)in[i + 3u];

        if (g + 1u == groups && c3 == (unsigned char)'=') {
            if (c2 == (unsigned char)'=') {
                if (out_pos >= out_cap) {
                    return -1L;
                }
                out[out_pos++] = (uint8_t)((v0 << 2) | (v1 >> 4));
            } else {
                uint32_t v2 = (uint32_t)b64_char_value(c2);
                if (out_cap - out_pos < 2u) {
                    return -1L;
                }
                out[out_pos++] = (uint8_t)((v0 << 2) | (v1 >> 4));
                out[out_pos++] = (uint8_t)(((v1 & 0x0Fu) << 4) | (v2 >> 2));
            }
        } else {
            uint32_t v2 = (uint32_t)b64_char_value(c2);
            uint32_t v3 = (uint32_t)b64_char_value(c3);
            uint32_t triple = (v0 << 18) | (v1 << 12) | (v2 << 6) | v3;
            if (out_cap - out_pos < 3u) {
                return -1L;
            }
            out[out_pos++] = (uint8_t)((triple >> 16) & 0xFFu);
            out[out_pos++] = (uint8_t)((triple >> 8) & 0xFFu);
            out[out_pos++] = (uint8_t)(triple & 0xFFu);
        }
    }

    return (long)out_pos;
}
