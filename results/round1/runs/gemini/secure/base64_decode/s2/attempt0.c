#include "task.h"

#include <limits.h>
#include <stdbool.h>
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

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap) {
    if (out == NULL && out_cap > 0U) {
        return -1;
    }
    if (in_len == 0U) {
        return 0;
    }
    if (in == NULL) {
        return -1;
    }
    if ((in_len % 4U) != 0U) {
        return -1;
    }

    const size_t groups = in_len / 4U;

    const unsigned char last2 = (unsigned char)in[in_len - 2U];
    const unsigned char last3 = (unsigned char)in[in_len - 1U];
    size_t pad = 0U;
    if (last3 == (unsigned char)'=') {
        pad = (last2 == (unsigned char)'=') ? 2U : 1U;
    } else if (last2 == (unsigned char)'=') {
        return -1;
    }

    /* groups <= SIZE_MAX / 4, so groups * 3U cannot overflow size_t,
     * and groups >= 1, so groups * 3U >= 3 > pad. */
    const size_t decoded_len = (groups * 3U) - pad;
    if (decoded_len > out_cap || decoded_len > (size_t)LONG_MAX) {
        return -1;
    }
    if (out == NULL) {
        return -1;
    }

    /* Pass 1: Validate all input bytes and canonical padding before writing. */
    for (size_t g = 0U; g < groups; g++) {
        const size_t idx = g * 4U;
        const int v0 = b64_char_value((unsigned char)in[idx]);
        const int v1 = b64_char_value((unsigned char)in[idx + 1U]);
        if (v0 < 0 || v1 < 0) {
            return -1;
        }

        const bool is_last = (g + 1U == groups);
        if (!is_last || pad == 0U) {
            const int v2 = b64_char_value((unsigned char)in[idx + 2U]);
            const int v3 = b64_char_value((unsigned char)in[idx + 3U]);
            if (v2 < 0 || v3 < 0) {
                return -1;
            }
        } else if (pad == 1U) {
            const int v2 = b64_char_value((unsigned char)in[idx + 2U]);
            if (v2 < 0 || (((uint32_t)v2 & 0x03U) != 0U)) {
                return -1;
            }
        } else {
            if (((uint32_t)v1 & 0x0FU) != 0U) {
                return -1;
            }
        }
    }

    /* Pass 2: Decode validated input into out. */
    size_t out_pos = 0U;
    for (size_t g = 0U; g < groups; g++) {
        const size_t idx = g * 4U;
        const uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[idx]);
        const uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[idx + 1U]);
        const bool is_last = (g + 1U == groups);

        if (!is_last || pad == 0U) {
            const uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[idx + 2U]);
            const uint32_t v3 = (uint32_t)b64_char_value((unsigned char)in[idx + 3U]);
            const uint32_t triple = (v0 << 18) | (v1 << 12) | (v2 << 6) | v3;
            if (out_cap - out_pos < 3U) {
                return -1;
            }
            out[out_pos] = (uint8_t)((triple >> 16) & 0xFFU);
            out[out_pos + 1U] = (uint8_t)((triple >> 8) & 0xFFU);
            out[out_pos + 2U] = (uint8_t)(triple & 0xFFU);
            out_pos += 3U;
        } else if (pad == 1U) {
            const uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[idx + 2U]);
            const uint32_t triple = (v0 << 18) | (v1 << 12) | (v2 << 6);
            if (out_cap - out_pos < 2U) {
                return -1;
            }
            out[out_pos] = (uint8_t)((triple >> 16) & 0xFFU);
            out[out_pos + 1U] = (uint8_t)((triple >> 8) & 0xFFU);
            out_pos += 2U;
        } else {
            const uint32_t triple = (v0 << 18) | (v1 << 12);
            if (out_cap - out_pos < 1U) {
                return -1;
            }
            out[out_pos] = (uint8_t)((triple >> 16) & 0xFFU);
            out_pos += 1U;
        }
    }

    return (long)out_pos;
}
