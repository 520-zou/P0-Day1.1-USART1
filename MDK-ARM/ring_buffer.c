#include "ring_buffer.h"

/* 初始化：把数组和读写位置绑到对象上 */
void rb_init(ring_buffer_t *rb, uint8_t *storage, uint16_t size)
{
    rb->buf  = storage;   /* 记住数组地址 */
    rb->size = size;      /* 记住总长度 */
    rb->head = 0;         /* 写位置清零 */
    rb->tail = 0;         /* 读位置清零 → head==tail 表示空 */
}

/* 空：读写位置重合 */
bool rb_is_empty(const ring_buffer_t *rb)
{
    return (rb->head == rb->tail);
}

/* 满：写位置的下一个位置撞上读位置（牺牲 1 格来区分"空"和"满"） */
bool rb_is_full(const ring_buffer_t *rb)
{
    return (uint16_t)((rb->head + 1u) % rb->size) == rb->tail;
}

/* 当前积压字节数 */
uint16_t rb_count(const ring_buffer_t *rb)
{
    uint16_t h = rb->head;        /* 先读到局部变量，避免两次读不一致 */
    uint16_t t = rb->tail;
    if (h >= t) return (uint16_t)(h - t);           /* 没有绕回：直接减 */
    return (uint16_t)(rb->size - t + h);            /* 绕回了：分两段加 */
}

/* 写 1 字节：成功 true，满返回 false */
bool rb_put(ring_buffer_t *rb, uint8_t byte)
{
    uint16_t next = (uint16_t)((rb->head + 1u) % rb->size);  /* 算下一个写位置，% 让它绕回 */
    if (next == rb->tail) return false;   /* 下一个位置是读位置 → 满了 */

    rb->buf[rb->head] = byte;             /* ① 先写数据 */
    rb->head = next;                      /* ② 再移动写位置（顺序不能反！） */
    return true;
}

/* 读 1 字节：成功 true，空返回 false */
bool rb_get(ring_buffer_t *rb, uint8_t *byte)
{
    if (rb->head == rb->tail) return false;   /* 空 */

    *byte = rb->buf[rb->tail];                /* ① 先取数据 */
    rb->tail = (uint16_t)((rb->tail + 1u) % rb->size);  /* ② 再移动读位置（顺序不能反！） */
    return true;
}
