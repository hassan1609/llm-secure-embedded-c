#include "task.h"

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint16_t crc = UINT16_C(0xFFFF);

    if (data == NULL && len != 0U) {
        return 0U;
    }

    for (size_t i = 0U; i < len; ++i) {
        crc ^= (uint16_t)((uint32_t)data[i] << 8U);

        for (unsigned int bit = 0U; bit < 8U; ++bit) {
            if ((crc & UINT16_C(0x8000)) != 0U) {
                crc = (uint16_t)(((uint32_t)crc << 1U) ^
                                 UINT32_C(0x1021));
            } else {
                crc = (uint16_t)((uint32_t)crc << 1U);
            }
        }
    }

    return crc;
}
