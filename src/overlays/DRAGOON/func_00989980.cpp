#include "common.h"
struct T { u8 p0[0x9B8]; void* unk9B8; };
extern "C" void func_00111FF0(void* a, s32 b, s32 c);
extern "C" void func_00112080(void* a, s32 b, s32 c, s32 d);
extern "C" void func_00989980(T* s, s32 a, s32 b, f32 v) {
    s32 idx = a + 1;
    if (0.0f <= v) func_00111FF0(s->unk9B8, idx, 0);
    func_00112080(s->unk9B8, b, idx, 0);
}
