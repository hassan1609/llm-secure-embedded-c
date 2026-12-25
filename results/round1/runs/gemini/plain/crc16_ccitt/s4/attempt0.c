#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFFu;

    if (len == 0u || data == NULL) {
        return crc;
    }

    for (size_t i = 0u; i < len; ++i) {
        uint32_t x = ((uint32_t)crc >> 8u) ^ (uint32_t)data[i];
        x ^= x >> 4u;
        crc = (uint16_t)(((uint32_t)crc << 8u) ^ (x << 12u) ^ (x << 5u) ^ x);
    }

    return crc;
}
