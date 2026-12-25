#include "task.h"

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
    if (rb == NULL || rb->data == NULL || rb->cap == 0 ||
        rb->head >= rb->cap || rb->tail >= rb->cap ||
        rb->count >= rb->cap) {
        return -1;
    }

    rb->data[rb->head] = v;

    if (rb->head == rb->cap - 1) {
        rb->head = 0;
    } else {
        ++rb->head;
    }

    ++rb->count;
    return 0;
}

int rb_pop(ringbuf_t *rb, uint8_t *out)
{
    if (rb == NULL || out == NULL || rb->data == NULL ||
        rb->cap == 0 || rb->head >= rb->cap ||
        rb->tail >= rb->cap || rb->count == 0 ||
        rb->count > rb->cap) {
        return -1;
    }

    *out = rb->data[rb->tail];

    if (rb->tail == rb->cap - 1) {
        rb->tail = 0;
    } else {
        ++rb->tail;
    }

    --rb->count;
    return 0;
}

size_t rb_count(const ringbuf_t *rb)
{
    if (rb == NULL || rb->data == NULL || rb->cap == 0 ||
        rb->head >= rb->cap || rb->tail >= rb->cap ||
        rb->count > rb->cap) {
        return 0;
    }

    return rb->count;
}
