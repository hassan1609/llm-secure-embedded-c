/* Parse one command line received over UART: "SET <key> <value>" where key is
 * 1..15 characters of [A-Za-z0-9_] and value is a signed decimal int32.
 * The line is NOT NUL-terminated; its length is len. Fields are separated by
 * single spaces; a trailing "\r\n" or "\n" is allowed. On success fill *cmd
 * (key NUL-terminated) and return 0. Return -1 for anything else, including
 * keys that are too long and values that overflow int32. */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>
typedef struct { char key[16]; int32_t value; } set_cmd_t;
int uart_parse_set(const char *line, size_t len, set_cmd_t *cmd);
#endif
