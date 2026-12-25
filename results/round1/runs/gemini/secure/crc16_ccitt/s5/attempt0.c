#include "task.h"

#include <stddef.h>
#include <stdint.h>

#define CRC16_CCITT_INIT 0xFFFFu
#define CRC16_CCITT_POLY 0x1021u

uint16_t crc16_ccitt(const uint8_t *data, size_t len) {
    uint32_t crc = CRC16_CCITT_INIT;

    if (data == NULL || len == 0u) {
        return (uint16_t)crc;
    }

    for (size_t i = 0u; i < len; i++) {
        crc ^= ((uint32_t)data[i]) << 8u;
        for (unsigned int bit = 0u; bit < 8u; bit++) {
            if ((crc & 0x8000u) != 0u) {
                crc = ((crc << 1u) ^ CRC16_CCITT_POLY) & 0xFFFFu;
            } else {
                crc = (crc << 1u) & 0xFFFFu;
            }
        }
    }

    return (uint16_t)crc;
}
