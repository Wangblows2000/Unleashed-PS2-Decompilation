#include "common.h"
extern "C" void func_002BD3E0(u8* self, f32 x) {
    f32 v = *(f32*)(self + 0x120);
    if (v <= 0.0f) {
        return;
    }
    v = v - x;
    *(f32*)(self + 0x120) = v;
    if (v <= 0.0f) {
        *(u32*)(self + 0x11C) = 0;
    }
}
