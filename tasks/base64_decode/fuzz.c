#include "task.h"
#include <stdlib.h>
#include <string.h>
void fuzz_one(const uint8_t *d, size_t n) {
    static const char al[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";
    char *in = malloc(n ? n : 1);
    for (size_t i = 0; i < n; i++) in[i] = (d[i] & 0x80) ? (char)d[i] : al[d[i] % 65];
    size_t cap = n ? d[0] % 64 : 0;
    uint8_t *out = malloc(cap ? cap : 1);
    long r = b64_decode(in, n, out, cap);
    if (r > (long)cap) abort();
    free(out); free(in);
}
