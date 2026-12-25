#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFFU;

    if (data == NULL || len == 0U) {
        return crc;
    }

    for (size_t i = 0U; i < len; ++i) {
        uint32_t x = ((uint32_t)(crc >> 8) ^ (uint32_t)data[i]) & 0xFFU;
        x ^= x >> 4;
        crc = (uint16_t)(((uint32_t)crc << 8) ^ (x << 12) ^ (x << 5) ^ x);
    }

    return crc;
}
