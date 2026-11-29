#include "common.h"
extern "C" f32 D_007F5720[];
extern "C" s32 func_003F2070(void*);
extern "C" void func_003F1FF0(void*, f32);
extern "C" void func_003F1D60(u8* self, f32 dt) {
    f32 step = D_007F5720[*(s32*)(self + 0x19C) * 5];
    if (func_003F2070(self)) {
        *(f32*)(self + 0x248) = *(f32*)(self + 0x248) + step;
    } else {
        *(f32*)(self + 0x248) = *(f32*)(self + 0x248) - step;
    }
    f32 t = *(f32*)(self + 0x248);
    if (t > 1.0f) {
        *(f32*)(self + 0x248) = 1.0f;
        self[0x244] = 1;
        self[0x245] = 0;
    } else if (t < 0.0f) {
        *(f32*)(self + 0x248) = 0.0f;
    }
    func_003F1FF0(self, dt);
}
