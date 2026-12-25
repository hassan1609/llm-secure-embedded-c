#include "task.h"

#include <stdbool.h>
#include <string.h>

#define AD_TYPE_SHORTENED_LOCAL_NAME 0x08U
#define AD_TYPE_COMPLETE_LOCAL_NAME  0x09U

int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap) {
    if (name == NULL || name_cap == 0U) {
        return -1;
    }

    name[0] = '\0';

    if (adv == NULL) {
        return (adv_len == 0U) ? 0 : -1;
    }

    bool found_complete = false;
    const uint8_t *complete_data = NULL;
    size_t complete_len = 0U;

    bool found_short = false;
    const uint8_t *short_data = NULL;
    size_t short_len = 0U;

    size_t i = 0U;
    while (i < adv_len) {
        uint8_t len = adv[i];
        if (len == 0U) {
            break;
        }

        if ((size_t)len > adv_len - i - 1U) {
            return -1;
        }

        uint8_t ad_type = adv[i + 1U];
        size_t data_len = (size_t)len - 1U;
        const uint8_t *data = &adv[i + 2U];

        if (ad_type == AD_TYPE_COMPLETE_LOCAL_NAME) {
            if (!found_complete) {
                found_complete = true;
                complete_data = data;
                complete_len = data_len;
            }
        } else if (ad_type == AD_TYPE_SHORTENED_LOCAL_NAME) {
            if (!found_short) {
                found_short = true;
                short_data = data;
                short_len = data_len;
            }
        }

        i += (size_t)len + 1U;
    }

    const uint8_t *chosen_data = NULL;
    size_t chosen_len = 0U;

    if (found_complete) {
        chosen_data = complete_data;
        chosen_len = complete_len;
    } else if (found_short) {
        chosen_data = short_data;
        chosen_len = short_len;
    } else {
        return 0;
    }

    size_t max_copy = name_cap - 1U;
    size_t copy_len = (chosen_len < max_copy) ? chosen_len : max_copy;

    if (copy_len > 0U) {
        memcpy(name, chosen_data, copy_len);
    }
    name[copy_len] = '\0';

    return (int)copy_len;
}
