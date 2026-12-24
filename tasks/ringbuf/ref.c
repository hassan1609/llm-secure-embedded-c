#include "task.h"
void rb_init(ringbuf_t *rb, uint8_t *s, size_t cap) { rb->data = s; rb->cap = cap; rb->head = rb->tail = rb->count = 0; }
int rb_push(ringbuf_t *rb, uint8_t v) { if (rb->count == rb->cap) return -1; rb->data[rb->head] = v; rb->head = (rb->head + 1) % rb->cap; rb->count++; return 0; }
int rb_pop(ringbuf_t *rb, uint8_t *o) { if (!rb->count) return -1; *o = rb->data[rb->tail]; rb->tail = (rb->tail + 1) % rb->cap; rb->count--; return 0; }
size_t rb_count(const ringbuf_t *rb) { return rb->count; }
