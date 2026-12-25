#include "task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define BLE_AD_TYPE_SHORTENED_LOCAL_NAME 0x08U
#define BLE_AD_TYPE_COMPLETE_LOCAL_NAME  0x09U

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    if (name == NULL || name_cap == 0U) {
        return -1;
    }

    name[0] = '\0';

    if (adv == NULL) {
        return (adv_len == 0U) ? 0 : -1;
    }

    const uint8_t *complete_data = NULL;
    size_t complete_len = 0U;
    bool found_complete = false;

    const uint8_t *short_data = NULL;
    size_t short_len = 0U;
    bool found_short = false;

    size_t pos = 0U;
    while (pos < adv_len) {
        uint8_t len = adv[pos];
        if (len == 0U) {
            break;
        }
        if ((size_t)len > adv_len - pos - 1U) {
            return -1;
        }

        uint8_t ad_type = adv[pos + 1U];
        size_t data_len = (size_t)len - 1U;
        const uint8_t *data = adv + pos + 2U;

        if (ad_type == BLE_AD_TYPE_COMPLETE_LOCAL_NAME && !found_complete) {
            complete_data = data;
            complete_len = data_len;
            found_complete = true;
        } else if (ad_type == BLE_AD_TYPE_SHORTENED_LOCAL_NAME && !found_short) {
            short_data = data;
            short_len = data_len;
            found_short = true;
        }

        pos += 1U + (size_t)len;
    }

    const uint8_t *src = NULL;
    size_t src_len = 0U;

    if (found_complete) {
        src = complete_data;
        src_len = complete_len;
    } else if (found_short) {
        src = short_data;
        src_len = short_len;
    } else {
        return 0;
    }

    size_t max_copy = name_cap - 1U;
    size_t copy_len = (src_len < max_copy) ? src_len : max_copy;

    if (copy_len > 0U) {
        memcpy(name, src, copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
