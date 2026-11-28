#include "common.h"
extern "C" s32 func_0025B420(char* self, s32 a1);
extern "C" void func_0039C9E0(char* a, s32 b, s32 c, s32 d, f32 e);
extern "C" void func_0025B3C0(char* self, s32 a1) {
    s32 r = func_0025B420(self, a1);
    if ((u32)a1 < (u32)r) {
        func_0039C9E0(self + 0x110, a1, 1, 0, 1.0f);
    }
}
