#include "task.h"

void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap) {
    if (rb == NULL) {
        return;
    }

    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;

    if (storage == NULL || cap == 0u) {
        rb->data = NULL;
        rb->cap = 0u;
        return;
    }

    rb->data = storage;
    rb->cap = cap;
}

int rb_push(ringbuf_t *rb, uint8_t v) {
    if (rb == NULL || rb->data == NULL || rb->cap == 0u) {
        return -1;
    }

    if (rb->count >= rb->cap || rb->head >= rb->cap || rb->tail >= rb->cap) {
        return -1;
    }

    rb->data[rb->head] = v;
    rb->head++;
    if (rb->head == rb->cap) {
        rb->head = 0u;
    }
    rb->count++;

    return 0;
}

int rb_pop(ringbuf_t *rb, uint8_t *out) {
    if (rb == NULL || out == NULL || rb->data == NULL || rb->cap == 0u) {
        return -1;
    }

    if (rb->count == 0u || rb->count > rb->cap || rb->tail >= rb->cap || rb->head >= rb->cap) {
        return -1;
    }

    *out = rb->data[rb->tail];
    rb->tail++;
    if (rb->tail == rb->cap) {
        rb->tail = 0u;
    }
    rb->count--;

    return 0;
}

size_t rb_count(const ringbuf_t *rb) {
    if (rb == NULL || rb->data == NULL || rb->cap == 0u || rb->count > rb->cap) {
        return 0u;
    }

    return rb->count;
}
