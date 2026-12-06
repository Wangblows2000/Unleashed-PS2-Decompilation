#include "common.h"
struct O { char pad0[0xA64]; s32 fA64; char pad1[0xB1C - 0xA68]; f32 fB1C; };
struct Self { char pad[0x5C]; s32 f5C; s32 f60; f32 f64; };
extern "C" O* func_00164070();
extern "C" s32 func_00680488();
extern "C" void func_00969BF0(O* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_00969780(O* o, s32 a);
extern "C" void EnmSpooky_CStateIdle_vfunc04_ENM_NIGH(Self* self) {
    O* o = func_00164070();
    self->f5C = 0;
    self->f60 = 0;
    self->f64 = 2.0f + 8.0f * (4.656613e-10f * (f32)func_00680488());
    func_00969BF0(o, 0xB, 1, 0, 0.2f);
    func_00969780(o, 0);
}
