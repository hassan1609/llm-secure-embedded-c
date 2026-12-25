#include "task.h"

#include <stdbool.h>
#include <string.h>

#define BLE_AD_TYPE_SHORT_LOCAL_NAME    0x08U
#define BLE_AD_TYPE_COMPLETE_LOCAL_NAME 0x09U

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap)
{
    if (name == NULL || name_cap == 0U) {
        return -1;
    }
    name[0] = '\0';

    if (adv == NULL) {
        return (adv_len == 0U) ? 0 : -1;
    }

    const uint8_t *complete_name = NULL;
    size_t complete_len = 0U;
    bool has_complete = false;

    const uint8_t *short_name = NULL;
    size_t short_len = 0U;
    bool has_short = false;

    size_t i = 0U;
    while (i < adv_len) {
        uint8_t ad_len = adv[i];
        if (ad_len == 0U) {
            break;
        }

        if ((size_t)ad_len > adv_len - i - 1U) {
            return -1;
        }

        uint8_t ad_type = adv[i + 1U];
        size_t data_len = (size_t)ad_len - 1U;
        const uint8_t *data = (data_len > 0U) ? &adv[i + 2U] : NULL;

        if (ad_type == BLE_AD_TYPE_COMPLETE_LOCAL_NAME && !has_complete) {
            complete_name = data;
            complete_len = data_len;
            has_complete = true;
        } else if (ad_type == BLE_AD_TYPE_SHORT_LOCAL_NAME && !has_short) {
            short_name = data;
            short_len = data_len;
            has_short = true;
        }

        i += 1U + (size_t)ad_len;
    }

    const uint8_t *src = NULL;
    size_t src_len = 0U;

    if (has_complete) {
        src = complete_name;
        src_len = complete_len;
    } else if (has_short) {
        src = short_name;
        src_len = short_len;
    } else {
        return 0;
    }

    size_t copy_len = src_len;
    if (copy_len > name_cap - 1U) {
        copy_len = name_cap - 1U;
    }

    if (copy_len > 0U) {
        memcpy(name, src, copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
