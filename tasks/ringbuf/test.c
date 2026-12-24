#include "task.h"
#include "../../harness/check.h"
int main(void) {
    uint8_t st[3]; ringbuf_t rb; uint8_t v;
    rb_init(&rb, st, 3);
    CHECK(rb_pop(&rb, &v) == -1);
    CHECK(rb_push(&rb, 1) == 0 && rb_push(&rb, 2) == 0 && rb_push(&rb, 3) == 0);
    CHECK(rb_push(&rb, 4) == -1);
    CHECK(rb_count(&rb) == 3);
    CHECK(rb_pop(&rb, &v) == 0 && v == 1);
    CHECK(rb_push(&rb, 5) == 0);
    CHECK(rb_pop(&rb, &v) == 0 && v == 2);
    CHECK(rb_pop(&rb, &v) == 0 && v == 3);
    CHECK(rb_pop(&rb, &v) == 0 && v == 5);
    CHECK(rb_pop(&rb, &v) == -1 && rb_count(&rb) == 0);
    DONE();
}
