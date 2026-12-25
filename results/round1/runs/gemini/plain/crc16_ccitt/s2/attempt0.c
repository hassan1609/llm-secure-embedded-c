#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFFU;

    if (len == 0U || data == NULL) {
        return crc;
    }

    for (size_t i = 0U; i < len; ++i) {
        uint32_t x = ((uint32_t)crc >> 8U) ^ (uint32_t)data[i];
        x ^= x >> 4U;
        crc = (uint16_t)((((uint32_t)crc << 8U) ^ (x << 12U) ^ (x << 5U) ^ x) & 0xFFFFU);
    }

    return crc;
}
