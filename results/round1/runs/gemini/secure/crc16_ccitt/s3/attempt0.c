#include "task.h"

#include <stddef.h>
#include <stdint.h>

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint32_t crc = UINT32_C(0xFFFF);

    if (data == NULL || len == 0U) {
        return (uint16_t)crc;
    }

    for (size_t i = 0U; i < len; ++i) {
        crc ^= (uint32_t)data[i] << 8;
        for (unsigned int bit = 0U; bit < 8U; ++bit) {
            uint32_t mask = UINT32_C(0) - ((crc >> 15) & UINT32_C(1));
            crc = ((crc << 1) ^ (UINT32_C(0x1021) & mask)) & UINT32_C(0xFFFF);
        }
    }

    return (uint16_t)crc;
}
