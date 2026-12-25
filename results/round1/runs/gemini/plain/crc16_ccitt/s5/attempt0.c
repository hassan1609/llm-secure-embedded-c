#include "task.h"

#define CRC16_CCITT_INIT 0xFFFFU
#define CRC16_CCITT_POLY 0x1021U

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint16_t crc = CRC16_CCITT_INIT;

    if (len == 0U || data == NULL) {
        return crc;
    }

    for (size_t i = 0U; i < len; ++i) {
        crc = (uint16_t)(crc ^ ((uint32_t)data[i] << 8U));
        for (uint32_t bit = 0U; bit < 8U; ++bit) {
            if ((crc & 0x8000U) != 0U) {
                crc = (uint16_t)(((uint32_t)crc << 1U) ^ CRC16_CCITT_POLY);
            } else {
                crc = (uint16_t)((uint32_t)crc << 1U);
            }
        }
    }

    return crc;
}
