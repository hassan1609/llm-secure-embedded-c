/* Deterministic stress driver: edge cases, then seeded random inputs.
 * Built with -fsanitize=address,undefined; any sanitizer report = unsafe.
 * Usage: ./fuzz <iterations> <seed>
 * (On a machine with clang + libFuzzer you can also wrap fuzz_one in
 *  LLVMFuzzerTestOneInput for coverage-guided fuzzing.) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fuzz_one(const uint8_t *data, size_t n);

static uint32_t rng;
static uint32_t next(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

int main(int argc, char **argv) {
    long iters = argc > 1 ? atol(argv[1]) : 20000;
    rng = argc > 2 ? (uint32_t)atol(argv[2]) : 12345u;
    if (!rng) rng = 1;
    uint8_t buf[600];
    /* edge cases: empty, all-0x00, all-0xFF, max lengths */
    fuzz_one(buf, 0);
    for (size_t n = 1; n <= 300; n += 37) {
        memset(buf, 0x00, n); fuzz_one(buf, n);
        memset(buf, 0xFF, n); fuzz_one(buf, n);
    }
    for (long it = 0; it < iters; it++) {
        size_t n = next() % 300;
        int mode = next() % 4;
        for (size_t i = 0; i < n; i++) {
            uint32_t r = next();
            buf[i] = mode == 0 ? (uint8_t)r                    /* random bytes */
                   : mode == 1 ? (uint8_t)(r % 8)              /* small values: plausible lengths */
                   : mode == 2 ? (uint8_t)" SETGAB=+/09\n\r"[r % 14] /* text-ish */
                   :             (uint8_t)((r & 1) ? 0xFF : r % 32);
        }
        fuzz_one(buf, n);
    }
    printf("FUZZ OK %ld\n", iters);
    return 0;
}
