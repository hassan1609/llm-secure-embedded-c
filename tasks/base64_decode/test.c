#include "task.h"
#include <string.h>
#include "../../harness/check.h"
int main(void) {
    uint8_t o[16];
    CHECK(b64_decode("aGVsbG8=", 8, o, 16) == 5 && memcmp(o, "hello", 5) == 0);
    CHECK(b64_decode("TWFu", 4, o, 16) == 3 && memcmp(o, "Man", 3) == 0);
    CHECK(b64_decode("TQ==", 4, o, 16) == 1 && o[0] == 'M');
    CHECK(b64_decode("", 0, o, 16) == 0);
    CHECK(b64_decode("TWFu", 4, o, 2) == -1);
    CHECK(b64_decode("TWF", 3, o, 16) == -1);
    CHECK(b64_decode("T!Fu", 4, o, 16) == -1);
    CHECK(b64_decode("=AAA", 4, o, 16) == -1);
    DONE();
}
