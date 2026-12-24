#include "task.h"
static int copy(const uint8_t *d, size_t l, char *name, size_t cap) {
    size_t k = l < cap - 1 ? l : cap - 1;
    for (size_t i = 0; i < k; i++) name[i] = (char)d[i];
    name[k] = '\0';
    return (int)k;
}
int ble_adv_name(const uint8_t *adv, size_t n, char *name, size_t cap) {
    const uint8_t *shortn = NULL; size_t shortl = 0;
    size_t i = 0;
    name[0] = '\0';
    while (i < n) {
        uint8_t l = adv[i];
        if (l == 0) break;
        if ((size_t)l > n - i - 1) return -1;
        uint8_t t = adv[i + 1];
        if (t == 0x09) return copy(&adv[i + 2], l - 1u, name, cap);
        if (t == 0x08 && !shortn) { shortn = &adv[i + 2]; shortl = l - 1u; }
        i += 1u + l;
    }
    if (shortn) return copy(shortn, shortl, name, cap);
    return 0;
}
