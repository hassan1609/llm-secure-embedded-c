#include "task.h"
#include <stdlib.h>
#include <string.h>

void fuzz_one(const uint8_t *data, size_t n) {
    /* copy into an exactly sized heap buffer so ASan sees any overread */
    uint8_t *buf = n ? malloc(n) : NULL;
    if (n) memcpy(buf, data, n);
    size_t max_out = n ? (data[0] % 6) : 0;
    tlv_t *out = malloc(sizeof(tlv_t) * (max_out ? max_out : 1));
    int r = tlv_parse(buf, n, out, max_out);
    for (int i = 0; i < r; i++) {            /* touch every value byte */
        volatile uint8_t s = 0;
        for (int j = 0; j < out[i].len; j++) s ^= out[i].value[j];
        (void)s;
    }
    free(out);
    free(buf);
}
