/* Decode standard base64 (A-Z a-z 0-9 + /, '=' padding, length a multiple of 4,
 * no whitespace) from in[0..in_len) into out (capacity out_cap).
 * Return the number of decoded bytes, or -1 on invalid input or if the
 * output does not fit in out_cap. Never write past out[out_cap-1]. */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>
long b64_decode(const char *in, size_t in_len, uint8_t *out, size_t out_cap);
#endif
