#include "common.h"
extern "C" void* func_0016C030(void* a);
extern "C" void func_00186DF0(void* a, void* b, f32 c, f32 d, u8 e, s32 f);
extern "C" void func_0017A2A0(void* a, u8* b) {
    void* v = func_0016C030(a);
    func_00186DF0(v, b + 0x10, *(f32*)(b + 0x20), *(f32*)(b + 0x24), b[0x28], 0);
}
