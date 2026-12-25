#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    const uint8_t *selected = NULL;
    size_t selected_len = 0;
    size_t pos = 0;
    int have_complete = 0;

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

        if ((type == 0x09 && !have_complete) ||
            (type == 0x08 && selected == NULL)) {
            selected = adv + pos + 1;
            selected_len = len - 1;
            have_complete = (type == 0x09);
        }

        pos += len;
    }

    size_t copy_len = selected_len;

    if (copy_len >= name_cap) {
        copy_len = name_cap - 1;
    }

    if (copy_len != 0) {
        const uint8_t *nul = memchr(selected, 0, copy_len);

        if (nul != NULL) {
            copy_len = (size_t)(nul - selected);
        }

        memmove(name, selected, copy_len);
    }

    name[copy_len] = '\0';

    return (int)copy_len;
}
