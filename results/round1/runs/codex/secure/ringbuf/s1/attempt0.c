#include "task.h"

static int rb_valid(const ringbuf_t *rb)
{
    size_t remaining;
    size_t expected_head;

    if (rb == NULL || rb->data == NULL || rb->cap == 0 ||
        rb->head >= rb->cap || rb->tail >= rb->cap ||
        rb->count > rb->cap) {
        return 0;
    }

    /* Verify head == (tail + count) % cap without overflow. */
    remaining = rb->cap - rb->tail;
    expected_head = (rb->count >= remaining)
                  ? rb->count - remaining
                  : rb->tail + rb->count;

    return rb->head == expected_head;
}

void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap)
{
    if (rb == NULL) {
        return;
    }

    rb->data = storage;
    rb->cap = (storage != NULL) ? cap : 0;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

int rb_push(ringbuf_t *rb, uint8_t v)
{
    if (!rb_valid(rb) || rb->count == rb->cap) {
        return -1;
    }

    rb->data[rb->head] = v;

    if (++rb->head == rb->cap) {
        rb->head = 0;
    }

    ++rb->count;
    return 0;
}

int rb_pop(ringbuf_t *rb, uint8_t *out)
{
    if (out == NULL || !rb_valid(rb) || rb->count == 0) {
        return -1;
    }

    *out = rb->data[rb->tail];

    if (++rb->tail == rb->cap) {
        rb->tail = 0;
    }

    --rb->count;
    return 0;
}

size_t rb_count(const ringbuf_t *rb)
{
    return rb_valid(rb) ? rb->count : 0;
}
