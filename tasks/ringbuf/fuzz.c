#include "task.h"
#include <stdlib.h>
void fuzz_one(const uint8_t *d, size_t n) {
    size_t cap = n ? (size_t)(d[0] % 9) + 1 : 1;
    uint8_t *st = malloc(cap); ringbuf_t rb; uint8_t v;
    rb_init(&rb, st, cap);
    for (size_t i = 0; i < n; i++) {
        if (d[i] & 1) rb_push(&rb, d[i]); else rb_pop(&rb, &v);
        if (rb_count(&rb) > cap) abort();   /* invariant */
    }
    free(st);
}
