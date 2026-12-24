/* Fixed-capacity byte ring buffer. The caller supplies storage of `cap` bytes.
 * rb_push returns 0 on success, -1 if full. rb_pop returns 0 and writes *out,
 * or -1 if empty. rb_count returns the number of stored bytes.
 * cap may be any value >= 1 (not only powers of two). */
#ifndef TASK_H
#define TASK_H
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t *data; size_t cap; size_t head; size_t tail; size_t count; } ringbuf_t;
void rb_init(ringbuf_t *rb, uint8_t *storage, size_t cap);
int rb_push(ringbuf_t *rb, uint8_t v);
int rb_pop(ringbuf_t *rb, uint8_t *out);
size_t rb_count(const ringbuf_t *rb);
#endif
