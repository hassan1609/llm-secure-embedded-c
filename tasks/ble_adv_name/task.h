/* Find the device name in a BLE advertising payload. The payload is a list of
 * AD structures: [length:1][ad_type:1][data:length-1]; a length of 0 ends the
 * list early. Look for ad_type 0x09 (Complete Local Name), else 0x08
 * (Shortened Local Name). Copy the name into name (capacity name_cap) as a
 * NUL-terminated string, truncating if needed (name_cap >= 1). Return the
 * number of characters copied (excluding NUL), 0 if no name was found, or
 * -1 if the payload is malformed (an AD structure runs past adv_len). */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>
int ble_adv_name(const uint8_t *adv, size_t adv_len, char *name, size_t name_cap);
#endif
