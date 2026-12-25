#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    const uint8_t *best = NULL;
    size_t best_len = 0;
    size_t pos = 0;
    size_t copied = 0;
    uint8_t best_type = 0;

    if (name == NULL || name_cap == 0) {
        return -1;
    }

    if (adv == NULL && adv_len != 0) {
        name[0] = '\0';
        return -1;
    }

    /* Validate the entire list before copying any name. */
    while (pos < adv_len) {
        size_t field_len = adv[pos++];

        if (field_len == 0) {
            break;
        }

        if (field_len > adv_len - pos) {
            name[0] = '\0';
            return -1;
        }

        uint8_t type = adv[pos];

        if ((type == 0x09 || type == 0x08) && type > best_type) {
            best = adv + pos + 1;
            best_len = field_len - 1;
            best_type = type;
        }

        pos += field_len;
    }

    if (best != NULL) {
        while (copied < best_len && copied < name_cap - 1 &&
               best[copied] != 0) {
            ++copied;
        }

        if (copied != 0) {
            memmove(name, best, copied);
        }
    }

    name[copied] = '\0';

    /* An AD name contains at most 254 bytes. */
    return (int)copied;
}
