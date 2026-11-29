#include "common.h"
struct B6 { u8 a, b; u8 pad[4]; };
static inline void zero(u32 n, void* p) {
    u8* q = (u8*)p;
    u32 c = n;
    if (q) {
        do { *q = 0; c--; q++; } while (c);
    }
}
struct S { char pad[0x26C]; s32 n26C; char pad2[0x286 - 0x270]; s8 b286; u8 b287; void* p288; void* p28C; };
extern "C" void func_0066EB90(void* a, void* b, B6* c);
extern "C" void func_00502AF0(S* s) {
    if (s->b286) {
        B6 t;
        zero(6, &t);
        t.a = 0;
        t.b = 0;
        s->b287 = 0;
        s->n26C = 0;
        func_0066EB90(s->p288, s->p28C, &t);
    }
}
