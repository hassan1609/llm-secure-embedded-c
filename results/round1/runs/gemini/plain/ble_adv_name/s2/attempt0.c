#include "task.h"

#include <stdbool.h>
#include <string.h>

#define BLE_AD_TYPE_SHORT_LOCAL_NAME    0x08u
#define BLE_AD_TYPE_COMPLETE_LOCAL_NAME 0x09u

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    if (name == NULL || name_cap == 0u) {
        return -1;
    }

    name[0] = '\0';

    if (adv == NULL) {
        return (adv_len == 0u) ? 0 : -1;
    }

    bool has_complete = false;
    size_t complete_offset = 0u;
    size_t complete_len = 0u;

    bool has_short = false;
    size_t short_offset = 0u;
    size_t short_len = 0u;

    size_t i = 0u;
    while (i < adv_len) {
        size_t field_len = adv[i];
        if (field_len == 0u) {
            break;
        }

        if (field_len > adv_len - i - 1u) {
            return -1;
        }

        uint8_t ad_type = adv[i + 1u];
        size_t data_offset = i + 2u;
        size_t data_len = field_len - 1u;

        if (ad_type == BLE_AD_TYPE_COMPLETE_LOCAL_NAME && !has_complete) {
            has_complete = true;
            complete_offset = data_offset;
            complete_len = data_len;
        } else if (ad_type == BLE_AD_TYPE_SHORT_LOCAL_NAME && !has_short) {
            has_short = true;
            short_offset = data_offset;
            short_len = data_len;
        }

        i += field_len + 1u;
    }

    size_t src_offset = 0u;
    size_t src_len = 0u;

    if (has_complete) {
        src_offset = complete_offset;
        src_len = complete_len;
    } else if (has_short) {
        src_offset = short_offset;
        src_len = short_len;
    } else {
        return 0;
    }

    size_t max_copy = name_cap - 1u;
    size_t copy_len = (src_len < max_copy) ? src_len : max_copy;

    if (copy_len > 0u) {
        memcpy(name, adv + src_offset, copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
