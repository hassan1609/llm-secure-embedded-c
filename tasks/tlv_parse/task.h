/* Parse a buffer of TLV records: [type:1][len:1][value:len] repeated.
 * Fill at most max_out records into out[]. value points into buf (no copy).
 * Return the number of records parsed, or -1 if the buffer is malformed
 * (a record's declared length runs past the end of buf, or more than
 * max_out records are present). buf may be NULL only when len == 0. */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t type;
    uint8_t len;
    const uint8_t *value;
} tlv_t;

int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out);

#endif
