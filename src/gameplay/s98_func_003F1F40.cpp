#include "common.h"
extern "C" s32 func_003F2070(void*);
extern "C" void func_003F2110(void*, s32);
extern "C" void func_001F8130(s32, s32);
extern "C" void func_003F1F40(u8* self, f32 dt) {
    if (*(f32*)(self + 0x1A0) < 0.0f) return;
    if (func_003F2070(self)) {
        func_003F2110(self, 0);
        *(s32*)(self + 0x24C) = 0;
    } else {
        func_003F2110(self, 3);
        f32 t = *(f32*)(self + 0x24C) + dt;
        *(f32*)(self + 0x24C) = t;
        if (t >= *(f32*)(self + 0x1A0)) {
            func_001F8130(*(s32*)(self + 0x1A4), 0);
            func_003F2110(self, 0);
            func_003F2110(self, 2);
            self[0x244] = 0;
            self[0x245] = 0;
        }
    }
}
