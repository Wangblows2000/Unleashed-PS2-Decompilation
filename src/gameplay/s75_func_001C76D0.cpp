#include "common.h"
struct A { char pad[0x170]; void* p; };
struct B { char pad[0x10]; s32 k; s32 out; };
extern "C" s32* func_0016E100(void* p);
extern "C" s32 func_001C76D0(A* a, B* b) {
    u32 r1 = 0;
    u32 r0 = 0;
    s32 k = b->k;
    if (k == 1) r0 |= 2;
    if (k == 2) r0 |= 4;
    if (k == 3) r0 |= 8;
    if (k == 4) r0 |= 0x10;
    if (k == 7) r0 |= 0x20;
    if (k == 8) r0 |= 0x40;
    if (k == 9) r0 |= 0x80;
    u32 f = func_0016E100(a->p)[2];
    if (f & 0x10000) r1 |= 2;
    if (f & 0x20000) r1 |= 4;
    if (f & 0x40000) r1 |= 8;
    if (f & 0x80000) r1 |= 0x10;
    if (f & 0x100000) r1 |= 0x20;
    if (f & 0x200000) r1 |= 0x40;
    if (r1 == 0) b->out = 0;
    else if (r0 == r1) b->out = 1;
    else b->out = 2;
    return 1;
}
