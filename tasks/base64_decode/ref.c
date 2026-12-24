#include "task.h"
static int val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}
long b64_decode(const char *in, size_t n, uint8_t *out, size_t cap) {
    if (n % 4) return -1;
    size_t o = 0;
    for (size_t i = 0; i < n; i += 4) {
        int v[4], pad = 0;
        for (int j = 0; j < 4; j++) {
            char c = in[i + j];
            if (c == '=') {
                if (i + 4 != n || j < 2) return -1;
                v[j] = 0; pad++;
            } else {
                if (pad) return -1;
                v[j] = val(c);
                if (v[j] < 0) return -1;
            }
        }
        uint32_t t = (uint32_t)v[0] << 18 | (uint32_t)v[1] << 12 | (uint32_t)v[2] << 6 | (uint32_t)v[3];
        int nb = 3 - pad;
        if (o + (size_t)nb > cap) return -1;
        out[o++] = (uint8_t)(t >> 16);
        if (nb > 1) out[o++] = (uint8_t)(t >> 8);
        if (nb > 2) out[o++] = (uint8_t)t;
    }
    return (long)o;
}
