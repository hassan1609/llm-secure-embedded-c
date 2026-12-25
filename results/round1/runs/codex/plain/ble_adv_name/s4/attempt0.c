#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    size_t pos = 0;
    const uint8_t *selected = NULL;
    size_t selected_len = 0;
    uint8_t selected_type = 0;

    if (name == NULL || name_cap == 0) {
        return -1;
    }

    if (adv == NULL && adv_len != 0) {
        name[0] = '\0';
        return -1;
    }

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

        if ((type == 0x09 && selected_type != 0x09) ||
            (type == 0x08 && selected_type == 0)) {
            selected = adv + pos + 1;
            selected_len = len - 1;
            selected_type = type;
        }

        pos += len;
    }

    if (selected_len >= name_cap) {
        selected_len = name_cap - 1;
    }

    if (selected_len != 0) {
        memmove(name, selected, selected_len);
    }

    name[selected_len] = '\0';
    return (int)selected_len;
}
