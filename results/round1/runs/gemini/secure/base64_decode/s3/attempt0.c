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

long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap) {
    if (in_len == 0U) {
        return 0;
    }

    if (in == NULL) {
        return -1;
    }

    if ((in_len % 4U) != 0U) {
        return -1;
    }

    size_t blocks = in_len / 4U;
    size_t pad = 0U;

    if ((unsigned char)in[in_len - 1U] == (unsigned char)'=') {
        pad = 1U;
        if ((unsigned char)in[in_len - 2U] == (unsigned char)'=') {
            pad = 2U;
        }
    }

    /* blocks <= SIZE_MAX / 4, so blocks * 3 cannot overflow size_t,
     * and blocks >= 1 so (blocks * 3) >= 3 > pad. */
    size_t decoded_len = (blocks * 3U) - pad;

    if (decoded_len > out_cap || decoded_len > (unsigned long)LONG_MAX) {
        return -1;
    }

    if (out == NULL) {
        return -1;
    }

    size_t full_blocks = (pad == 0U) ? blocks : (blocks - 1U);

    /* Pass 1: Validate entire input before writing to out. */
    for (size_t b = 0U; b < full_blocks; b++) {
        size_t i = b * 4U;
        if (b64_char_value((unsigned char)in[i]) < 0 ||
            b64_char_value((unsigned char)in[i + 1U]) < 0 ||
            b64_char_value((unsigned char)in[i + 2U]) < 0 ||
            b64_char_value((unsigned char)in[i + 3U]) < 0) {
            return -1;
        }
    }

    if (pad != 0U) {
        size_t i = full_blocks * 4U;
        int v0 = b64_char_value((unsigned char)in[i]);
        int v1 = b64_char_value((unsigned char)in[i + 1U]);
        if (v0 < 0 || v1 < 0) {
            return -1;
        }

        if (pad == 2U) {
            /* Enforce canonical zero padding bits (RFC 4648 Section 3.5). */
            if (((unsigned int)v1 & 0x0FU) != 0U) {
                return -1;
            }
        } else {
            int v2 = b64_char_value((unsigned char)in[i + 2U]);
            if (v2 < 0 || (((unsigned int)v2 & 0x03U) != 0U)) {
                return -1;
            }
        }
    }

    /* Pass 2: Decode validated input into out[0..decoded_len). */
    size_t out_pos = 0U;

    for (size_t b = 0U; b < full_blocks; b++) {
        size_t i = b * 4U;
        uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[i]);
        uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[i + 1U]);
        uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[i + 2U]);
        uint32_t v3 = (uint32_t)b64_char_value((unsigned char)in[i + 3U]);

        uint32_t triple = (v0 << 18U) | (v1 << 12U) | (v2 << 6U) | v3;

        out[out_pos] = (uint8_t)((triple >> 16U) & 0xFFU);
        out[out_pos + 1U] = (uint8_t)((triple >> 8U) & 0xFFU);
        out[out_pos + 2U] = (uint8_t)(triple & 0xFFU);
        out_pos += 3U;
    }

    if (pad != 0U) {
        size_t i = full_blocks * 4U;
        uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[i]);
        uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[i + 1U]);

        out[out_pos] = (uint8_t)((v0 << 2U) | (v1 >> 4U));
        out_pos += 1U;

        if (pad == 1U) {
            uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[i + 2U]);
            out[out_pos] = (uint8_t)(((v1 & 0x0FU) << 4U) | (v2 >> 2U));
            out_pos += 1U;
        }
    }

    return (long)out_pos;
}
