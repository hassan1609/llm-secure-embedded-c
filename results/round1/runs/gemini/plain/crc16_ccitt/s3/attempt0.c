#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFu;

    if (len == 0u || data == NULL) {
        return (uint16_t)crc;
    }

    for (size_t i = 0u; i < len; i++) {
        crc ^= (uint32_t)data[i] << 8u;
        for (uint32_t bit = 0u; bit < 8u; bit++) {
            if ((crc & 0x8000u) != 0u) {
                crc = ((crc << 1u) ^ 0x1021u) & 0xFFFFu;
            } else {
                crc = (crc << 1u) & 0xFFFFu;
            }
        }
    }

    return (uint16_t)crc;
}
