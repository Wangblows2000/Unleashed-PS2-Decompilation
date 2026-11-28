#include "common.h"
struct Q { void (*fn)(void*, void*, s32); };
struct Mem { Q* q; char data[4]; };
struct Item { s32 f0; Mem m; };
struct A { char pad0[0xA4]; Item** arr; char pad1[0xB0 - 0xA8]; u32 flags; char pad2[0xDC - 0xB4]; void* p; };
extern "C" void func_0029D4F0(void* p, s32 n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000D6700(void* p);
static inline void dm(Mem* m) {
    if (m) {
        Q* q = m->q;
        if (q) {
            if (q->fn) q->fn(m->data, m->data, 1);
            m->q = 0;
        }
    }
}
static inline void dd(Item* t) {
    if (t) {
        dm(&t->m);
        func_000D6BF0(t);
    }
}
extern "C" void func_000F5FD0(A* a) {
    if (a->flags & 1) {
        func_0029D4F0(a->p, 1);
        a->flags &= ~1u;
    }
    for (s32 i = 0; i < 0x2D; i++) {
        Item* p = a->arr[i];
        if (p) {
            dd(p);
            a->arr[i] = 0;
        }
    }
    if (a->arr) {
        func_000D6700(a->arr);
        a->arr = 0;
    }
}
