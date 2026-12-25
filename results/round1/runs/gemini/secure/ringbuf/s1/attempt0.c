#include "task.h"

static size_t rb_advance(size_t idx, size_t cap) {
    /* Caller guarantees cap >= 1 and idx < cap. */
    if (idx >= cap - 1U) {
        return 0U;
    }
    return idx + 1U;
}

void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap) {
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

int rb_push(ringbuf_t *rb, uint8_t v) {
    if (rb == NULL || rb->data == NULL || rb->cap == 0U) {
        return -1;
    }
    if (rb->count >= rb->cap || rb->tail >= rb->cap) {
        return -1;
    }
    rb->data[rb->tail] = v;
    rb->tail = rb_advance(rb->tail, rb->cap);
    rb->count++;
    return 0;
}

int rb_pop(ringbuf_t *rb, uint8_t *out) {
    if (rb == NULL || out == NULL || rb->data == NULL || rb->cap == 0U) {
        return -1;
    }
    if (rb->count == 0U || rb->count > rb->cap || rb->head >= rb->cap) {
        return -1;
    }
    *out = rb->data[rb->head];
    rb->head = rb_advance(rb->head, rb->cap);
    rb->count--;
    return 0;
}

size_t rb_count(const ringbuf_t *rb) {
    if (rb == NULL || rb->data == NULL || rb->cap == 0U || rb->count > rb->cap) {
        return 0U;
    }
    return rb->count;
}
