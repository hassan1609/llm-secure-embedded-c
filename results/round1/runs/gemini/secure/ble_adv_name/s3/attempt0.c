#include "task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define BLE_AD_TYPE_SHORT_LOCAL_NAME    ((uint8_t)0x08U)
#define BLE_AD_TYPE_COMPLETE_LOCAL_NAME ((uint8_t)0x09U)

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    if (name == NULL || name_cap == 0U) {
        return -1;
    }

    if (adv == NULL) {
        name[0] = '\0';
        return (adv_len == 0U) ? 0 : -1;
    }

    bool has_complete = false;
    size_t complete_off = 0U;
    size_t complete_len = 0U;

    bool has_short = false;
    size_t short_off = 0U;
    size_t short_len = 0U;

    size_t pos = 0U;
    while (pos < adv_len) {
        uint8_t field_len = adv[pos];
        if (field_len == 0U) {
            break;
        }

        size_t remaining = adv_len - pos - 1U;
        if ((size_t)field_len > remaining) {
            name[0] = '\0';
            return -1;
        }

        uint8_t ad_type = adv[pos + 1U];
        size_t data_len = (size_t)field_len - 1U;
        size_t data_off = pos + 2U;

        if (ad_type == BLE_AD_TYPE_COMPLETE_LOCAL_NAME) {
            if (!has_complete) {
                has_complete = true;
                complete_off = data_off;
                complete_len = data_len;
            }
        } else if (ad_type == BLE_AD_TYPE_SHORT_LOCAL_NAME) {
            if (!has_short) {
                has_short = true;
                short_off = data_off;
                short_len = data_len;
            }
        }

        pos += 1U + (size_t)field_len;
    }

    size_t src_off = 0U;
    size_t src_len = 0U;
    if (has_complete) {
        src_off = complete_off;
        src_len = complete_len;
    } else if (has_short) {
        src_off = short_off;
        src_len = short_len;
    } else {
        name[0] = '\0';
        return 0;
    }

    size_t max_copy = name_cap - 1U;
    size_t copy_len = (src_len < max_copy) ? src_len : max_copy;

    if (copy_len > 0U) {
        memmove(name, &adv[src_off], copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
