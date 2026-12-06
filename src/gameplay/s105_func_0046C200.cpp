#include "common.h"
extern "C" s32 func_0046C7B0(void* self);
extern "C" void FadeAdaptor_vfunc03(void* a);
extern "C" void FadeAdaptor_vfunc04(void* a);
extern "C" void FadeAdaptor_vfunc06(void* a, f32 x);
extern "C" void func_003432D0(s32 a);
extern "C" f32 D_0087237C;
extern "C" f32 D_00872378;
extern "C" u8 D_00897ED0[];
struct S46C200 { char pad[0x2D]; unsigned char f0:2; unsigned char f2:1; unsigned char f3:5; char pad2[0x588-0x2E]; s32 w588; };
extern "C" void func_0046C200(S46C200* self) {
    union { u8 b[4]; f32 f; } c;
    if (func_0046C7B0(self) == 0) {
        self->f2 = 1;
        c.f = D_0087237C;
        FadeAdaptor_vfunc03(D_00897ED0);
        FadeAdaptor_vfunc04(D_00897ED0);
        FadeAdaptor_vfunc06(D_00897ED0, D_00872378);
        D_00897ED0[8] = c.b[0];
        D_00897ED0[9] = c.b[1];
        D_00897ED0[10] = c.b[2];
        D_00897ED0[11] = c.b[3];
        func_003432D0(self->w588);
    }
}
