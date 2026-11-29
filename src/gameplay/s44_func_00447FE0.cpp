#include "common.h"
struct S44J { void* p; char pad[0x7C]; s32 st; char pad2[0x28]; f32 vAC; f32 vB0; };
extern "C" f32 func_00238B10(void*, s32, f32);
extern "C" void func_00447FE0(S44J* self, s32 st, s32 t, f32 v) {
    if (self->st != st) {
        if (st == 9) {
            if (t != 0) {
                self->vB0 = func_00238B10(self->p, t, 1.0f);
            }
        }
    }
    self->st = st;
    s32 j = st << 2;
    *(f32*)(j + (s32)self + 0xC4) = v;
    if (st == 6) {
        *(s32*)&self->vAC = 0;
    }
}
