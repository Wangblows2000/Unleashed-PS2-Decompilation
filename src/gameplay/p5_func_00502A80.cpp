#include "common.h"
struct B { u8 b[6]; };
struct S { char pad[0x26C]; s32 m26C; char pad2[0x16]; s8 m286; u8 m287; void* m288; void* m28C; };
extern "C" void func_0066EB90(void* a, void* b, B* c);
static inline void zero(void* d) {
    u8* q = (u8*)d;
    u32 i = sizeof(B);
    if (q == 0) return;
    do { *q++ = 0; } while (--i);
}
extern "C" void func_00502A80(S* p) {
    if (p->m286) {
        B buf;
        zero(&buf);
        buf.b[0] = 1;
        buf.b[1] = 0x7F;
        p->m287 = 1;
        p->m26C = 0;
        func_0066EB90(p->m288, p->m28C, &buf);
    }
}
