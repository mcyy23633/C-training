/*
 * 環形緩衝區（ring buffer）實作練習
 *
 * 用途：固定大小的先進先出（FIFO）佇列，適合感測器取樣這類
 *       「生產者一直寫入、消費者慢慢讀出」的情境，不需要動態配置記憶體。
 *
 * 設計選擇（先講清楚，免得誤用）：
 *   - 容量固定，編譯期決定，不做 malloc。
 *   - 寫滿時覆寫最舊的一筆（overwrite-oldest），並用 dropped 計數
 *     記錄被丟掉幾筆，讓呼叫端知道資料有遺失，而不是默默遺失。
 *     若你的情境不能遺失資料，寫入前應先檢查 ring_is_full()。
 *   - 單執行緒使用；多執行緒／中斷情境需要另外加同步機制，本練習不涵蓋。
 *
 * 編譯與執行（main 內含自我測試，全部通過才印出 PASS）：
 *   gcc -std=c11 -Wall -Wextra -Werror "環形緩衝區實作練習.c" -o ring_buffer
 *   ./ring_buffer
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define RING_CAPACITY 8

typedef struct {
    int data[RING_CAPACITY];
    size_t head;    /* 下一筆要讀出的位置 */
    size_t count;   /* 目前存了幾筆，0..RING_CAPACITY */
    size_t dropped; /* 因寫滿覆寫而被丟掉的累計筆數 */
} RingBuffer;

static void ring_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->count = 0;
    rb->dropped = 0;
}

static bool ring_is_empty(const RingBuffer *rb)
{
    return rb->count == 0;
}

static bool ring_is_full(const RingBuffer *rb)
{
    return rb->count == RING_CAPACITY;
}

/* 寫入一筆；若已寫滿，覆寫最舊的一筆並累計 dropped。 */
static void ring_push(RingBuffer *rb, int value)
{
    if (ring_is_full(rb)) {
        /* 最舊的一筆就在 head，覆寫它之後 head 前進一格 */
        rb->data[rb->head] = value;
        rb->head = (rb->head + 1) % RING_CAPACITY;
        rb->dropped++;
        return;
    }
    size_t tail = (rb->head + rb->count) % RING_CAPACITY;
    rb->data[tail] = value;
    rb->count++;
}

/* 讀出最舊的一筆；空的時候回傳 false，不動 *out。 */
static bool ring_pop(RingBuffer *rb, int *out)
{
    if (ring_is_empty(rb)) {
        return false;
    }
    *out = rb->data[rb->head];
    rb->head = (rb->head + 1) % RING_CAPACITY;
    rb->count--;
    return true;
}

/* 只看最舊的一筆、不取出；空的時候回傳 false。 */
static bool ring_peek(const RingBuffer *rb, int *out)
{
    if (ring_is_empty(rb)) {
        return false;
    }
    *out = rb->data[rb->head];
    return true;
}

/* ---------------- 自我測試 ---------------- */

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    RingBuffer rb;
    int v = -1;

    /* 1. 空緩衝區：pop / peek 都應失敗，且不改動輸出變數 */
    ring_init(&rb);
    CHECK(ring_is_empty(&rb));
    CHECK(!ring_is_full(&rb));
    CHECK(!ring_pop(&rb, &v) && v == -1);
    CHECK(!ring_peek(&rb, &v) && v == -1);

    /* 2. 基本 FIFO 順序 */
    ring_push(&rb, 10);
    ring_push(&rb, 20);
    ring_push(&rb, 30);
    CHECK(rb.count == 3);
    CHECK(ring_peek(&rb, &v) && v == 10);
    CHECK(rb.count == 3); /* peek 不取出 */
    CHECK(ring_pop(&rb, &v) && v == 10);
    CHECK(ring_pop(&rb, &v) && v == 20);
    CHECK(ring_pop(&rb, &v) && v == 30);
    CHECK(ring_is_empty(&rb));

    /* 3. 繞回（wrap-around）：head 前進後再寫入，順序仍正確 */
    for (int i = 1; i <= RING_CAPACITY; i++) {
        ring_push(&rb, i);
    }
    CHECK(ring_is_full(&rb));
    CHECK(ring_pop(&rb, &v) && v == 1);
    CHECK(ring_pop(&rb, &v) && v == 2);
    ring_push(&rb, 9);   /* 寫到陣列開頭繞回的位置 */
    ring_push(&rb, 10);
    CHECK(ring_is_full(&rb));
    for (int expect = 3; expect <= 10; expect++) {
        CHECK(ring_pop(&rb, &v) && v == expect);
    }
    CHECK(ring_is_empty(&rb));
    CHECK(rb.dropped == 0);

    /* 4. 寫滿覆寫最舊：多寫 3 筆，最舊 3 筆被丟掉且 dropped 有計數 */
    ring_init(&rb);
    for (int i = 1; i <= RING_CAPACITY + 3; i++) {
        ring_push(&rb, i);
    }
    CHECK(ring_is_full(&rb));
    CHECK(rb.dropped == 3);
    for (int expect = 4; expect <= RING_CAPACITY + 3; expect++) {
        CHECK(ring_pop(&rb, &v) && v == expect);
    }
    CHECK(ring_is_empty(&rb));

    /* 5. 交錯寫入／讀出，模擬感測器持續取樣、主程式分批讀取 */
    ring_init(&rb);
    int produced = 0;
    int consumed = 0;
    ring_push(&rb, produced++); /* 先墊一筆，讓緩衝區保持有資料 */
    for (int round = 0; round < 100; round++) {
        ring_push(&rb, produced++);
        ring_push(&rb, produced++);
        CHECK(ring_pop(&rb, &v) && v == consumed++);
        CHECK(ring_pop(&rb, &v) && v == consumed++);
    }
    CHECK(rb.dropped == 0);
    while (ring_pop(&rb, &v)) {
        CHECK(v == consumed++);
    }
    CHECK(produced == consumed);

    if (failures == 0) {
        printf("PASS: ring buffer tests (capacity=%d)\n", RING_CAPACITY);
        return EXIT_SUCCESS;
    }
    printf("FAILED: %d check(s)\n", failures);
    return EXIT_FAILURE;
}
