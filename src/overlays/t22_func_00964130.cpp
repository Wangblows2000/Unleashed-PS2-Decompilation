#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct O { char pad0[0x9F0]; f32 f9F0; f32 f9F4; char pad1[0xA64 - 0x9F8]; s32 fA64; char pad2[0xA90 - 0xA68]; char mA90[0x10]; };
struct Self { char pad[0x5C]; s32 f5C; s32 f60; s32 f64; f32 f68; s32 f6C; s32 f70; };
extern "C" {
extern u8 D_007C2DD0[];
O* func_00164070();
f32 func_0095FAF0(O* o, f32 a, f32 b);
void func_0095F6F0(O* o, s32 a, s32 b, s32 c, f32 f);
void func_0095F8D0(O* o, s32 a, s32 b);
}
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void EnmReckLess_CStateEscape_vfunc04_ENM_NIGH(Self* self) {
    O* o = func_00164070();
    self->f68 = func_0095FAF0(o, o->f9F0, o->f9F4);
    self->f6C = 0;
    self->f70 = 0;
    self->f5C = 100;
    self->f60 = 0;
    self->f64 = 0;
    func_008D0250(o->mA90, D_007C2DD0);
    o->fA64 = 1;
    func_0095F6F0(o, 0x15, 0, 0, 0.2f);
    func_0095F8D0(o, 0x136AE, 0);
}
