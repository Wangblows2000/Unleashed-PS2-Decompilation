#include "common.h"
struct Mm { char b[0x40]; };
extern "C" f32 D_00870488;
extern "C" void func_001FA500(Mm*, void*, void*);
extern "C" void func_001FA490(Mm*, void*);
extern "C" void func_001FA090(Mm*, f32, f32, f32);
extern "C" void Matrix4_Multiply_InPlace(Mm*, Mm*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9650(Mm*, void*, void*, unsigned, int);
extern "C" void func_0048A5A0(u8* self) {
    if (*(s32*)(self + 0x424) != 2) {
        Mm a;
        Mm b;
        func_001FA500(&a, self + 0x360, self + 0x3A0);
        func_001FA490(&b, self + 0x3E0);
        void* s2;
        void* s1;
        void* s0;
        if (*(s32*)(self + 0x424) == 0) {
            f32 f = 0.5f / *(f32*)(self + 0x450);
            s2 = self + 0x2F8;
            s1 = self + 0x1A0;
            s0 = self + 0x31C;
            func_001FA090(&b, D_00870488 * f, D_00870488 * f, 1.0f);
        } else {
            s2 = self + 0x2E0;
            s1 = self + 0x60;
            s0 = self + 0x310;
        }
        Matrix4_Multiply_InPlace(&a, &b);
        func_000D9530(s2);
        func_000D9650(&a, s1, s0, 0x80000000u, 0);
    }
}
