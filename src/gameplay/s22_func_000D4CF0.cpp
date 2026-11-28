#include "common.h"
struct Slot { int f0, f4, f8, fc, f10; u8 f14; char pad[3]; int f18; u8 f1C; char pad2[0x7F]; int f9C, fA0, fA4, fA8; };
struct Pool { char pad[0x20]; Slot* head; Slot* tail; Slot* arr; u32 count; u32 used; };
extern "C" int func_000D4CF0(Pool* p, int a, int b, int c, int d) {
    int idx;
    u32 i;
    if (p->used < p->count) {
        for (i = 0; i < p->count; i++) {
            if (!p->arr[i].f0) { idx = i; goto found; }
        }
        idx = -1;
    } else idx = -1;
    found:
    Slot* s = &p->arr[idx];
    s->f0 = 1; s->f4 = 0; s->f8 = d; s->f10 = b; s->f14 = 0;
    s->f9C = -1; s->fA0 = -1; s->fA4 = 0; s->fA8 = 0;
    p->used++;
    s->f18 = a;
    s->f1C = 0;
    if (s) {
        if (!p->head) { p->head = s; p->tail = s; }
        else { p->tail->fA8 = (int)s; p->tail = s; }
    }
    return idx;
}
