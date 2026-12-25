#include "task.h"

#include <limits.h>

static int b64_val(unsigned char c) {
    if (c >= 'A' && c <= 'Z') {
        return (int)(c - 'A');
    }
    if (c >= 'a' && c <= 'z') {
        return (int)(c - 'a' + 26);
    }
    if (c >= '0' && c <= '9') {
        return (int)(c - '0' + 52);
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
    if (in_len == 0U) {
        return 0L;
    }
    if (in == NULL || out == NULL) {
        return -1L;
    }
    if ((in_len & 3U) != 0U) {
        return -1L;
    }

    size_t pad = 0U;
    if (in[in_len - 1U] == '=') {
        pad = (in[in_len - 2U] == '=') ? 2U : 1U;
    }

    size_t out_len = (in_len / 4U) * 3U - pad;
    if (out_len > out_cap || out_len > (size_t)LONG_MAX) {
        return -1L;
    }

    size_t full_blocks_end = (pad == 0U) ? in_len : (in_len - 4U);
    size_t out_idx = 0U;

    for (size_t i = 0U; i < full_blocks_end; i += 4U) {
        int v0 = b64_val((unsigned char)in[i]);
        int v1 = b64_val((unsigned char)in[i + 1U]);
        int v2 = b64_val((unsigned char)in[i + 2U]);
        int v3 = b64_val((unsigned char)in[i + 3U]);

        if (v0 < 0 || v1 < 0 || v2 < 0 || v3 < 0) {
            return -1L;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6) |
                          (uint32_t)v3;

        out[out_idx++] = (uint8_t)((triple >> 16) & 0xFFU);
        out[out_idx++] = (uint8_t)((triple >> 8) & 0xFFU);
        out[out_idx++] = (uint8_t)(triple & 0xFFU);
    }

    if (pad == 1U) {
        int v0 = b64_val((unsigned char)in[full_blocks_end]);
        int v1 = b64_val((unsigned char)in[full_blocks_end + 1U]);
        int v2 = b64_val((unsigned char)in[full_blocks_end + 2U]);

        if (v0 < 0 || v1 < 0 || v2 < 0 || ((uint32_t)v2 & 0x03U) != 0U) {
            return -1L;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6);

        out[out_idx++] = (uint8_t)((triple >> 16) & 0xFFU);
        out[out_idx++] = (uint8_t)((triple >> 8) & 0xFFU);
    } else if (pad == 2U) {
        int v0 = b64_val((unsigned char)in[full_blocks_end]);
        int v1 = b64_val((unsigned char)in[full_blocks_end + 1U]);

        if (v0 < 0 || v1 < 0 || ((uint32_t)v1 & 0x0FU) != 0U) {
            return -1L;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12);

        out[out_idx++] = (uint8_t)((triple >> 16) & 0xFFU);
    }

    return (long)out_idx;
}
