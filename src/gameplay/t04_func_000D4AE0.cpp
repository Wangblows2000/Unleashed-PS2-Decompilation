#include "common.h"
struct E { s32 used; s32 f4; s32 f8; s32 fC; s32 f10; s8 f14; char p15[3]; s32 f18; char f1C[0x80]; s32 f9C; s32 fA0; s32 fA4; E* next; };
struct S {
    char pad[0x20]; E* head; E* tail; E* pool; u32 cap; u32 count;
    s32 findFree() {
        if (count < cap) {
            for (u32 i = 0; i < cap; i++) {
                if (pool[i].used == 0) return i;
            }
        }
        return -1;
    }
    void append(E* e) {
        if (e) {
            if (head == 0) { head = e; tail = e; }
            else { tail->next = e; tail = e; }
        }
    }
};
extern "C" s32 func_000D64C0();
extern "C" s32 func_000D4AE0(S* s, s32 a, s32 b, s32 c) {
    s32 idx = s->findFree();
    E* e = &s->pool[idx];
    e->used = 1;
    e->f4 = 0;
    e->f8 = c;
    e->f10 = 0;
    e->f14 = 1;
    e->f9C = b;
    e->fA0 = func_000D64C0();
    e->fA4 = 0;
    e->next = 0;
    s->count++;
    e->f18 = a;
    e->f1C[0] = 0;
    s->append(e);
    return idx;
}
