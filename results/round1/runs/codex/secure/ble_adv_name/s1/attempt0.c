#include "task.h"
#include <string.h>

int ble_adv_name(const uint8_t *adv, size_t adv_len,
                 char *name, size_t name_cap)
{
    size_t pos = 0;
    size_t name_offset = 0;
    size_t name_len = 0;
    uint8_t selected_type = 0;

    if (name == NULL || name_cap == 0) {
        return -1;
    }

    if (adv == NULL && adv_len != 0) {
        name[0] = '\0';
        return -1;
    }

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

        if ((type == 0x09 && selected_type != 0x09) ||
            (type == 0x08 && selected_type == 0)) {
            selected_type = type;
            name_offset = pos + 1;
            name_len = field_len - 1;
        }

        pos += field_len;
    }

    if (name_len > name_cap - 1) {
        name_len = name_cap - 1;
    }

    size_t copied = 0;
    while (copied < name_len && adv[name_offset + copied] != 0) {
        ++copied;
    }

    if (copied != 0) {
        memmove(name, adv + name_offset, copied);
    }

    name[copied] = '\0';
    return (int)copied;
}
