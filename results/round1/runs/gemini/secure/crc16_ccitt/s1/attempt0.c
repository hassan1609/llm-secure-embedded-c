#include "task.h"

#include <stddef.h>
#include <stdint.h>

#define CRC16_CCITT_INIT UINT32_C(0xFFFF)
#define CRC16_CCITT_POLY UINT32_C(0x1021)
#define CRC16_CCITT_MSB  UINT32_C(0x8000)
#define CRC16_CCITT_MASK UINT32_C(0xFFFF)

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint32_t crc = CRC16_CCITT_INIT;

    if ((data == NULL) || (len == 0U)) {
        return (uint16_t)crc;
    }

    for (size_t i = 0U; i < len; i++) {
        crc ^= ((uint32_t)data[i] << 8U);

        for (unsigned int bit = 0U; bit < 8U; bit++) {
            if ((crc & CRC16_CCITT_MSB) != 0U) {
                crc = ((crc << 1U) ^ CRC16_CCITT_POLY) & CRC16_CCITT_MASK;
            } else {
                crc = (crc << 1U) & CRC16_CCITT_MASK;
            }
        }
    }

    return (uint16_t)crc;
}
