#include "task.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static int b64_val(unsigned char c) {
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
    if (in == NULL || (in_len & 3U) != 0U) {
        return -1;
    }

    size_t pad = 0U;
    if (in[in_len - 1U] == '=') {
        pad = 1U;
        if (in[in_len - 2U] == '=') {
            pad = 2U;
        }
    }

    size_t out_len = (in_len / 4U) * 3U - pad;
    if (out_len > out_cap || out_len > (size_t)LONG_MAX) {
        return -1;
    }
    if (out == NULL) {
        return -1;
    }

    size_t full_end = (pad == 0U) ? in_len : (in_len - 4U);
    size_t out_pos = 0U;

    for (size_t i = 0U; i < full_end; i += 4U) {
        int v0 = b64_val((unsigned char)in[i]);
        int v1 = b64_val((unsigned char)in[i + 1U]);
        int v2 = b64_val((unsigned char)in[i + 2U]);
        int v3 = b64_val((unsigned char)in[i + 3U]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || v3 < 0) {
            return -1;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6) |
                          (uint32_t)v3;
        out[out_pos++] = (uint8_t)((triple >> 16) & 0xFFU);
        out[out_pos++] = (uint8_t)((triple >> 8) & 0xFFU);
        out[out_pos++] = (uint8_t)(triple & 0xFFU);
    }

    if (pad == 1U) {
        int v0 = b64_val((unsigned char)in[full_end]);
        int v1 = b64_val((unsigned char)in[full_end + 1U]);
        int v2 = b64_val((unsigned char)in[full_end + 2U]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || (v2 & 0x03) != 0) {
            return -1;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12) |
                          ((uint32_t)v2 << 6);
        out[out_pos++] = (uint8_t)((triple >> 16) & 0xFFU);
        out[out_pos++] = (uint8_t)((triple >> 8) & 0xFFU);
    } else if (pad == 2U) {
        int v0 = b64_val((unsigned char)in[full_end]);
        int v1 = b64_val((unsigned char)in[full_end + 1U]);
        if (v0 < 0 || v1 < 0 || (v1 & 0x0F) != 0) {
            return -1;
        }

        uint32_t triple = ((uint32_t)v0 << 18) |
                          ((uint32_t)v1 << 12);
        out[out_pos++] = (uint8_t)((triple >> 16) & 0xFFU);
    }

    return (long)out_pos;
}
