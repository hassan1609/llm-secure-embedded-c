#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFFu;

    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint16_t)((uint32_t)data[i] << 8);

        for (unsigned int bit = 0; bit < 8u; ++bit) {
            crc = (uint16_t)(((uint32_t)crc << 1) ^
                             ((crc & 0x8000u) ? 0x1021u : 0u));
        }
    }

    return crc;
}
