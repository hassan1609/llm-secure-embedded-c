#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    size_t pos = 0;
    size_t name_start = 0;
    size_t name_len = 0;
    uint8_t selected_type = 0;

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

        if ((type == 0x09 || type == 0x08) && type > selected_type) {
            selected_type = type;
            name_start = pos + 1;
            name_len = len - 1;
        }

        pos += len;
    }

    if (name_len >= name_cap) {
        name_len = name_cap - 1;
    }

    if (name_len > 0) {
        memmove(name, adv + name_start, name_len);
    }

    name[name_len] = '\0';
    return (int)name_len;
}
