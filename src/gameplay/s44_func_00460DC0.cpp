#include "common.h"
struct S44AF { char pad[0x224]; char sub[0x30]; u8 v254; u8 v255; };
extern "C" s32 func_003D8530(void*);
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D82F0(void*, s32);
extern "C" void func_00460DC0(S44AF* self) {
    if (func_003D8530(self->sub) == 0) {
        func_003D82B0(self->sub, 0);
        func_003D83D0(self->sub, 0.0f);
        func_003D82C0(self->sub, 0);
        func_003D82F0(self->sub, 0);
        self->v255 = 0;
        self->v254 = 0;
    }
}
