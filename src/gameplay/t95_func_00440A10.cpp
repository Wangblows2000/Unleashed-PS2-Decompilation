#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" s32* func_000D6550(u32 n, s32 a, s32 b, s32 c);
struct N {
    s32 a0; s32 key; s32 n8; s32 refs; s32 n10; s32* p14; s32* p18; s32* p1C; void* prev; N* next;
    N() { a0 = 1; key = 0; n8 = 0; refs = 0; p18 = 0; p1C = 0; prev = 0; next = 0; p14 = 0; n10 = 0; }
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct O { char pad[0x24]; N* head; };
extern "C" N* func_00440A10(O* o, s32 n, s32 key) {
    N* f = 0;
    for (N* p = o->head; p; p = p->next) {
        if (key == p->key) {
            p->refs++;
            return p;
        }
        if (!f && p->key == 0) f = p;
    }
    if (!f) {
        f = new N;
        N* old = o->head;
        o->head = f;
        f->next = old;
        if (old) old->prev = f;
        f->prev = o;
    }
    if (f) {
        u32 m = (n + 3) & ~3;
        s32* buf = func_000D6550(m << 3, 0, 0, 0);
        f->p14 = buf;
        f->p18 = buf;
        f->p1C = f->p14 + m;
        for (s32 i = 0; i < n; i++) {
            f->p18[i] = 0;
            f->p1C[i] = 0;
        }
        f->key = key;
        f->n8 = n;
        f->refs = 1;
        f->n10 = 0;
    }
    return f;
}
