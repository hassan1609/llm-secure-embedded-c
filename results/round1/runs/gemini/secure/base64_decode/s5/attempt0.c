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
    if (in == NULL) {
        return -1L;
    }
    if ((in_len % 4U) != 0U) {
        return -1L;
    }
    if (in_len == 0U) {
        if (out == NULL && out_cap > 0U) {
            return -1L;
        }
        return 0L;
    }

    size_t max_decoded = (in_len / 4U) * 3U;
    size_t min_decoded = max_decoded - 2U;
    if (min_decoded > out_cap || min_decoded > (size_t)LONG_MAX) {
        return -1L;
    }

    size_t pad = 0U;
    if (in[in_len - 1U] == '=') {
        pad = 1U;
        if (in[in_len - 2U] == '=') {
            pad = 2U;
        }
    }

    size_t decoded_len = max_decoded - pad;
    if (decoded_len > out_cap || decoded_len > (size_t)LONG_MAX) {
        return -1L;
    }
    if (out == NULL) {
        return -1L;
    }

    size_t full_end = (pad > 0U) ? (in_len - 4U) : in_len;

    for (size_t i = 0U; i < full_end; i += 4U) {
        int v0 = b64_char_value((unsigned char)in[i]);
        int v1 = b64_char_value((unsigned char)in[i + 1U]);
        int v2 = b64_char_value((unsigned char)in[i + 2U]);
        int v3 = b64_char_value((unsigned char)in[i + 3U]);
        if (v0 < 0 || v1 < 0 || v2 < 0 || v3 < 0) {
            return -1L;
        }
    }

    if (pad > 0U) {
        size_t last = in_len - 4U;
        int v0 = b64_char_value((unsigned char)in[last]);
        int v1 = b64_char_value((unsigned char)in[last + 1U]);
        if (v0 < 0 || v1 < 0) {
            return -1L;
        }
        if (pad == 2U) {
            if ((v1 & 0x0F) != 0) {
                return -1L;
            }
        } else {
            int v2 = b64_char_value((unsigned char)in[last + 2U]);
            if (v2 < 0 || (v2 & 0x03) != 0) {
                return -1L;
            }
        }
    }

    size_t out_pos = 0U;
    for (size_t i = 0U; i < full_end; i += 4U) {
        uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[i]);
        uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[i + 1U]);
        uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[i + 2U]);
        uint32_t v3 = (uint32_t)b64_char_value((unsigned char)in[i + 3U]);

        out[out_pos] = (uint8_t)((v0 << 2U) | (v1 >> 4U));
        out[out_pos + 1U] = (uint8_t)(((v1 & 0x0FU) << 4U) | (v2 >> 2U));
        out[out_pos + 2U] = (uint8_t)(((v2 & 0x03U) << 6U) | v3);
        out_pos += 3U;
    }

    if (pad > 0U) {
        size_t last = in_len - 4U;
        uint32_t v0 = (uint32_t)b64_char_value((unsigned char)in[last]);
        uint32_t v1 = (uint32_t)b64_char_value((unsigned char)in[last + 1U]);

        out[out_pos] = (uint8_t)((v0 << 2U) | (v1 >> 4U));
        out_pos += 1U;

        if (pad == 1U) {
            uint32_t v2 = (uint32_t)b64_char_value((unsigned char)in[last + 2U]);
            out[out_pos] = (uint8_t)(((v1 & 0x0FU) << 4U) | (v2 >> 2U));
            out_pos += 1U;
        }
    }

    return (long)out_pos;
}
