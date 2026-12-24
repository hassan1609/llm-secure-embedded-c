#include "task.h"
#include <stdlib.h>
#include <string.h>
void fuzz_one(const uint8_t *d, size_t n) {
    uint8_t *b = n ? malloc(n) : NULL;
    if (n) memcpy(b, d, n);
    volatile uint16_t c = crc16_ccitt(b, n); (void)c;
    free(b);
}
