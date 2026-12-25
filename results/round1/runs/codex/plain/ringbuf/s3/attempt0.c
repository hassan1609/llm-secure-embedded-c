#include "task.h"

void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap)
{
    rb->data = storage;
    rb->cap = cap;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

int rb_push(ringbuf_t *rb, uint8_t v)
{
    if (rb->count == rb->cap) {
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
    if (rb->count == 0) {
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
    return rb->count;
}
