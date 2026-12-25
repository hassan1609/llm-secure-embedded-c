#include "task.h"

#include <stdbool.h>
#include <string.h>

#define BLE_AD_TYPE_SHORTENED_LOCAL_NAME 0x08u
#define BLE_AD_TYPE_COMPLETE_LOCAL_NAME  0x09u

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    if (name == NULL || name_cap == 0u) {
        return -1;
    }

    name[0] = '\0';

    if (adv == NULL) {
        return (adv_len == 0u) ? 0 : -1;
    }

    bool found_complete = false;
    size_t complete_off = 0u;
    size_t complete_len = 0u;

    bool found_short = false;
    size_t short_off = 0u;
    size_t short_len = 0u;

    size_t i = 0u;
    while (i < adv_len) {
        uint8_t len = adv[i];
        if (len == 0u) {
            break;
        }

        if ((size_t)len > adv_len - i - 1u) {
            return -1;
        }

        uint8_t ad_type = adv[i + 1u];
        size_t data_off = i + 2u;
        size_t data_len = (size_t)len - 1u;

        if (ad_type == BLE_AD_TYPE_COMPLETE_LOCAL_NAME && !found_complete) {
            found_complete = true;
            complete_off = data_off;
            complete_len = data_len;
        } else if (ad_type == BLE_AD_TYPE_SHORTENED_LOCAL_NAME && !found_short) {
            found_short = true;
            short_off = data_off;
            short_len = data_len;
        }

        i += (size_t)len + 1u;
    }

    size_t name_off = 0u;
    size_t name_len = 0u;
    if (found_complete) {
        name_off = complete_off;
        name_len = complete_len;
    } else if (found_short) {
        name_off = short_off;
        name_len = short_len;
    } else {
        return 0;
    }

    size_t max_copy = name_cap - 1u;
    size_t copy_len = (name_len < max_copy) ? name_len : max_copy;

    if (copy_len > 0u) {
        memcpy(name, &adv[name_off], copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
