#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    size_t pos = 0;
    size_t best_pos = 0;
    size_t best_len = 0;
    uint8_t best_type = 0;
    size_t copied = 0;

    if (name == NULL || name_cap == 0) {
        return -1;
    }

    if (adv == NULL && adv_len != 0) {
        name[0] = '\0';
        return -1;
    }

    while (pos < adv_len) {
        size_t len = adv[pos++];

        if (len == 0) {
            break;
        }

        if (len > adv_len - pos) {
            name[0] = '\0';
            return -1;
        }

        uint8_t type = adv[pos];

        if ((type == 0x09 && best_type != 0x09) ||
            (type == 0x08 && best_type == 0)) {
            best_type = type;
            best_pos = pos + 1;
            best_len = len - 1;
        }

        pos += len;
    }

    /* Limit the copy to the validated field and available output space. */
    while (copied < best_len && copied < name_cap - 1 &&
           adv[best_pos + copied] != 0) {
        ++copied;
    }

    if (copied != 0) {
        memmove(name, adv + best_pos, copied);
    }

    name[copied] = '\0';
    return (int)copied;
}
