#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    const uint8_t *best = NULL;
    size_t best_len = 0;
    uint8_t best_type = 0;
    size_t pos = 0;

    while (pos < adv_len) {
        uint8_t len = adv[pos++];

        if (len == 0) {
            break;
        }

        if (len > adv_len - pos) {
            name[0] = '\0';
            return -1;
        }

        uint8_t type = adv[pos];

        if ((type == 0x09 || type == 0x08) && type > best_type) {
            best = adv + pos + 1;
            best_len = (size_t)len - 1;
            best_type = type;
        }

        pos += len;
    }

    if (best_len >= name_cap) {
        best_len = name_cap - 1;
    }

    if (best_len > 0) {
        memmove(name, best, best_len);
    }

    name[best_len] = '\0';
    return (int)best_len;
}
