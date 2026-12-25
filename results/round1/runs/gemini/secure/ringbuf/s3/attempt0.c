#include "task.h"

#include <stddef.h>
#include <stdint.h>

void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap)
{
    if (rb == NULL) {
        return;
    }

    if (storage == NULL || cap == 0U) {
        rb->data = NULL;
        rb->cap = 0U;
        rb->head = 0U;
        rb->tail = 0U;
        rb->count = 0U;
        return;
    }

    rb->data = storage;
    rb->cap = cap;
    rb->head = 0U;
    rb->tail = 0U;
    rb->count = 0U;
}

int rb_push(ringbuf_t *rb, uint8_t v)
{
    if (rb == NULL || rb->data == NULL || rb->cap == 0U) {
        return -1;
    }

    if (rb->count >= rb->cap || rb->tail >= rb->cap) {
        return -1;
    }

    rb->data[rb->tail] = v;
    if (rb->tail >= rb->cap - 1U) {
        rb->tail = 0U;
    } else {
        rb->tail++;
    }
    rb->count++;

    return 0;
}

int rb_pop(ringbuf_t *rb, uint8_t *out)
{
    if (rb == NULL || rb->data == NULL || out == NULL || rb->cap == 0U) {
        return -1;
    }

    if (rb->count == 0U || rb->count > rb->cap || rb->head >= rb->cap) {
        return -1;
    }

    *out = rb->data[rb->head];
    if (rb->head >= rb->cap - 1U) {
        rb->head = 0U;
    } else {
        rb->head++;
    }
    rb->count--;

    return 0;
}

size_t rb_count(const ringbuf_t *rb)
{
    if (rb == NULL || rb->data == NULL || rb->cap == 0U) {
        return 0U;
    }

    if (rb->count > rb->cap) {
        return rb->cap;
    }

    return rb->count;
}
