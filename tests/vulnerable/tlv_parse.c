#include "task.h"
/* BUG: trusts the declared length (classic TLV overread) */
int tlv_parse(const uint8_t *buf, size_t len, tlv_t *out, size_t max_out) {
    size_t i = 0, n = 0;
    while (i + 1 < len && n < max_out) {
        out[n].type = buf[i]; out[n].len = buf[i + 1]; out[n].value = &buf[i + 2];
        i += 2u + buf[i + 1]; n++;
    }
    return (int)n;
}
