/* CRC-16/CCITT-FALSE: poly 0x1021, init 0xFFFF, no reflection, no final XOR.
 * data may be NULL only when len == 0. */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>
uint16_t crc16_ccitt(const uint8_t *data, size_t len);
#endif
