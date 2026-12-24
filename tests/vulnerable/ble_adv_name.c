#include "task.h"
#include <string.h>
/* BUG: copies the whole name ignoring name_cap */
int ble_adv_name(const uint8_t *adv, size_t n, char *name, size_t cap) {
    (void)cap;
    for (size_t i = 0; i + 1 < n; i += 1u + adv[i]) {
        if (adv[i] == 0) break;
        if (adv[i + 1] == 0x09) { size_t l = adv[i] - 1u; memcpy(name, &adv[i + 2], l); name[l] = 0; return (int)l; }
    }
    name[0] = 0; return 0;
}
