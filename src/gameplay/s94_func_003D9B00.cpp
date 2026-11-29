#include "common.h"
extern "C" void func_003D9BE0(void* a, void* b);
extern f32 D_00870468;
struct S94C { char pad[0x3E0]; f32 f3E0; char pad2[0xFB8]; f32 f139C; };
struct S94O { char pad[4]; f32 f4; char pad2[4]; f32 fC; u8 f10; u8 f11; u8 f12; char pad3; f32 f14; };
extern "C" s32 func_003D9B00(S94O* self, S94C* ctx) {
    f32 c = self->fC;
    f32 t = self->f4;
    if (t != c) {
        self->fC = c + D_00870468 * (t - c);
    }
    if (self->f10 == 0) {
        if (self->f12 == 1) {
            self->f12 = 0;
        }
        return 0;
    }
    self->f14 = self->f14 + ctx->f3E0;
    f32 v = self->f4 - ctx->f139C * ctx->f3E0;
    self->f4 = v;
    if (v <= 0.0f) {
        if (self->f10) self->f10 = 0;
        self->f4 = 0.0f;
    }
    func_003D9BE0(self, (u8*)self + 0x20);
    return 1;
}
