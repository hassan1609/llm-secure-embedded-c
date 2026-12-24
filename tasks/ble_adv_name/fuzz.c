#include "task.h"
#include <stdlib.h>
#include <string.h>
void fuzz_one(const uint8_t *d, size_t n) {
    uint8_t *adv = malloc(n ? n : 1);
    if (n) memcpy(adv, d, n);
    for (size_t i = 1; i < n; i += 4) adv[i] = (adv[i] & 1) ? 0x09 : adv[i];  /* plant name types */
    size_t cap = n ? (d[0] % 12) + 1 : 1;
    char *name = malloc(cap);
    int r = ble_adv_name(adv, n, name, cap);
    if (r >= 0 && (size_t)r >= cap) abort();
    if (r >= 0 && name[r] != '\0') abort();       /* must be NUL-terminated at r */
    free(name); free(adv);
}
