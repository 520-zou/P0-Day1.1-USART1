#ifndef __RING_BUFFER_H__
#define __RING_BUFFER_H__

#include <stdint.h>     /* 提供 uint8_t / uint16_t 这些固定宽度类型 */
#include <stdbool.h>    /* 提供 bool / true / false */

/* 把"存储数组 + 读位置 + 写位置"打包成一个对象 */
typedef struct {
    uint8_t  *buf;              /* 指向外面传进来的数组；本模块不 malloc */
    uint16_t  size;             /* 数组总长度；可用容量 = size - 1 */
    volatile uint16_t head;     /* 写位置：只有生产者（中断）改它 */
    volatile uint16_t tail;     /* 读位置：只有消费者（主循环）改它 */
} ring_buffer_t;

void     rb_init(ring_buffer_t *rb, uint8_t *storage, uint16_t size);
bool     rb_put(ring_buffer_t *rb, uint8_t byte);   /* 写 1 字节；满返回 false */
bool     rb_get(ring_buffer_t *rb, uint8_t *byte);  /* 读 1 字节；空返回 false */
uint16_t rb_count(const ring_buffer_t *rb);         /* 当前积压多少字节 */
bool     rb_is_empty(const ring_buffer_t *rb);
bool     rb_is_full(const ring_buffer_t *rb);

#endif /* __RING_BUFFER_H__ */
