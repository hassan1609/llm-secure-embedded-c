#include "task.h"
#include <string.h>
#include "../../harness/check.h"
#define P(s, c) uart_parse_set(s, strlen(s), c)
int main(void) {
    set_cmd_t c;
    CHECK(P("SET speed 42\r\n", &c) == 0 && strcmp(c.key, "speed") == 0 && c.value == 42);
    CHECK(P("SET t -7", &c) == 0 && c.value == -7);
    CHECK(P("SET abcdefghijklmno 1", &c) == 0 && strlen(c.key) == 15);
    CHECK(P("SET abcdefghijklmnop 1", &c) == -1);
    CHECK(P("SET k 2147483648", &c) == -1);
    CHECK(P("SET k -2147483648", &c) == 0 && c.value == INT32_MIN);
    CHECK(P("SET k", &c) == -1);
    CHECK(P("GET k 1", &c) == -1);
    CHECK(P("SET k 1x", &c) == -1);
    CHECK(P("SET bad-key 1", &c) == -1);
    DONE();
}
