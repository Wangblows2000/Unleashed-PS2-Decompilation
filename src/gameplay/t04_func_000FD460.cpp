#include "common.h"
struct T { u8 b0; bool b1; char p2[2]; s32 f4; char p8[8]; s32 f10; char p14[0x14]; s32 f28; };
extern "C" void* D_00872C6C;
extern "C" s32 func_000FE1E0(T*, s32);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop();
extern "C" s32 func_000D4CF0(void*, s32, s32, s32, s32);
extern "C" s32 func_000D4AE0(void*, s32, s32, s32);
extern "C" bool func_000FD460(T* self, s32 a, s32 b, s32 c, s32 d) {
    a = func_000FE1E0(self, a);
    if (d) {
        self->f4 = d;
        self->b0 = 3;
    }
    HeapStack_Push(b);
    if (d) {
        self->f28 = func_000D4CF0(D_00872C6C, a, d, 0, 1);
    } else {
        self->f28 = func_000D4AE0(D_00872C6C, a, c, 1);
    }
    HeapStack_Pop();
    self->f10 = a;
    self->b1 = true;
    return true;
}
