#include "common.h"
extern "C" f32 func_001EC4E0();
extern "C" void func_003D8670(void* a, f32 b);
extern "C" void func_003D6BA0(char* self, f32 dt) {
    f32 h = 0.5f * dt;
    f32 r = func_001EC4E0();
    for (int i = 0; i < 2; i++) {
        func_003D8670(self + i * 16 + 0x90, h);
    }
    f32 t = *(f32*)(self + 0xB0) - r;
    *(f32*)(self + 0xB0) = t;
    if (t < 0.0f) *(f32*)(self + 0xB0) = 0.0f;
}
