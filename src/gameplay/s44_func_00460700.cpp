#include "common.h"
struct S44AB { char pad[0x1AC]; f32 v1AC; char pad1[0x224 - 0x1B0]; char sub[0x28]; f32 v24C; s32 v250; u8 v254; u8 v255; char pad2[0x2B0 - 0x256]; s32 v2B0; };
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D82F0(void*, s32);
extern "C" void func_00460790(S44AB*, f32);
extern "C" void func_00460700(S44AB* self, f32 v) {
    func_003D82B0(self->sub, 0);
    func_003D83D0(self->sub, 0.0f);
    func_003D82C0(self->sub, 0);
    func_003D82F0(self->sub, 0);
    self->v255 = self->v255 + 1;
    if (self->v2B0 != 0) {
        self->v24C = self->v1AC;
        self->v2B0 = 0;
    } else {
        self->v24C = 0.0f;
    }
    func_00460790(self, v);
}
