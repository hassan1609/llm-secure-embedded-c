#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFFu;

    if (data == NULL && len != 0u) {
        return 0u;
    }

    for (size_t i = 0u; i < len; ++i) {
        crc ^= (uint16_t)((uint32_t)data[i] << 8u);

        for (unsigned int bit = 0u; bit < 8u; ++bit) {
            if ((crc & 0x8000u) != 0u) {
                crc = (uint16_t)(((uint32_t)crc << 1u) ^ 0x1021u);
            } else {
                crc = (uint16_t)((uint32_t)crc << 1u);
            }
        }
    }

    return crc;
}
