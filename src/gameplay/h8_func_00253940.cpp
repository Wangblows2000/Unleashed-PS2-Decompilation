#include "common.h"
extern "C" void func_002539B0(s32* self);
extern "C" void func_00253940(s32* self, f32 d) {
    if (self[0] > 0) {
        f32 v = *(f32*)(self + 1) - d;
        *(f32*)(self + 1) = v;
        if (v < 0.0f) {
            func_002539B0(self);
        }
    }
}
