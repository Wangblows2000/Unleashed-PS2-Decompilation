#include "common.h"
extern "C" s32 func_00100740(void*, void*);
extern "C" void func_004D6700(void*, void*, void*, f32, s32);
extern "C" void BasicString_AssignCStr(void*, void*);
extern "C" void func_003F58A0(u8* self, void* a1, void* a2, f32 f) {
    if (func_00100740(self + 0xCC, a1)) {
        f32 r;
        if (f <= 1.0f) r = 1.0f; else r = 1.0f / f;
        if (func_00100740(self + 0xCC, a1)) func_004D6700(*(void**)(self + 0x88), a1, a2, r, 0);
        BasicString_AssignCStr(self + 0xCC, a1);
    }
}
