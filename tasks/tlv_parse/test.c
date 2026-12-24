#include "task.h"
#include "../../harness/check.h"

int main(void) {
    tlv_t out[4];
    const uint8_t ok[] = {1, 2, 0xAA, 0xBB, 2, 0, 3, 1, 0x55};
    CHECK(tlv_parse(ok, sizeof ok, out, 4) == 3);
    CHECK(out[0].type == 1 && out[0].len == 2 && out[0].value[1] == 0xBB);
    CHECK(out[1].type == 2 && out[1].len == 0);
    CHECK(out[2].type == 3 && out[2].value[0] == 0x55);
    const uint8_t overrun[] = {1, 5, 0xAA};
    CHECK(tlv_parse(overrun, sizeof overrun, out, 4) == -1);
    const uint8_t half[] = {1};
    CHECK(tlv_parse(half, sizeof half, out, 4) == -1);
    const uint8_t many[] = {1, 0, 1, 0, 1, 0};
    CHECK(tlv_parse(many, sizeof many, out, 2) == -1);
    CHECK(tlv_parse(NULL, 0, out, 4) == 0);
    DONE();
}
