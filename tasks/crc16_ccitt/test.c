#include "task.h"
#include "../../harness/check.h"
int main(void) {
    CHECK(crc16_ccitt((const uint8_t *)"123456789", 9) == 0x29B1);
    CHECK(crc16_ccitt(NULL, 0) == 0xFFFF);
    const uint8_t z[1] = {0};
    CHECK(crc16_ccitt(z, 1) == 0xE1F0);
    DONE();
}
