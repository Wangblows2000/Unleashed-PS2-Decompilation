#include "common.h"
struct O { char pad0[4]; };
struct Self { char pad[0x5C]; s32 f5C; s32 f60; char pad1[8]; s32 f6C; s32 f70; };
extern "C" O* func_00164070();
extern "C" s32 func_00680488();
extern "C" void func_00969BF0(O* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_00969780(O* o, s32 a);
extern "C" void EnmSpooky_CStateKamae_vfunc04_ENM_NIGH(Self* self) {
    O* o = func_00164070();
    self->f5C = 0;
    self->f60 = (s32)(5.0f * (4.656613e-10f * (f32)func_00680488()));
    self->f6C = 0;
    self->f70 = 1;
    func_00969BF0(o, 0xB, 1, 0, 0.2f);
    func_00969780(o, 1);
}
