#ifndef AOC_HEAP_H_
#define AOC_HEAP_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <assert.h>

typedef enum {
    MIN = 0,
    MAX = 1
} HeapType;

typedef struct {
    int64_t cost;
    uint64_t state;
} HeapNode;

typedef struct {
    HeapNode *items;
    size_t count;
    size_t capacity;
    HeapType type;
} Heap;

static inline bool heap_has_priority(const Heap *h, HeapNode a, HeapNode b) {
    return (h->type == MAX) ? (a.cost > b.cost) : (a.cost < b.cost);
}

static inline void heap_push(Heap *h, int64_t cost, uint64_t state) {
    HeapNode node = { .cost = cost, .state = state };
    da_append(h, node);

    size_t i = h->count - 1;
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (!heap_has_priority(h, h->items[i], h->items[parent])) break;

        HeapNode tmp = h->items[parent];
        h->items[parent] = h->items[i];
        h->items[i] = tmp;
        i = parent;
    }
}

static inline HeapNode heap_pop(Heap *h) {
    assert(h->count > 0 && "Popped from an empty Heap");
    HeapNode top = h->items[0];
    h->count--;

    if (h->count > 0) {
        h->items[0] = h->items[h->count];

        size_t i = 0;
        while (true) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;
            size_t target = i;

            if (left < h->count && heap_has_priority(h, h->items[left], h->items[target])) {
                target = left;
            }
            if (right < h->count && heap_has_priority(h, h->items[right], h->items[target])) {
                target = right;
            }
            if (target == i) break;

            HeapNode tmp = h->items[i];
            h->items[i] = h->items[target];
            h->items[target] = tmp;
            i = target;
        }
    }

    return top;
}

static inline bool heap_empty(const Heap *h) {
    return h->count == 0;
}

static inline void heap_clear(Heap *h) {
    h->count = 0;
}

static inline void heap_free(Heap *h) {
    da_free(*h);
}

#endif // AOC_HEAP_H_

