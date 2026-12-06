/* w22: ENM_DAY 0x008E3D60. Copies owner parameters into this, assigns a name from one of two owner members depending on a toggle at owner+0xA94, flags +0x90 when owner+0xA10 is 90.0f or 270.0f, assigns the default name and calls func_008E2E80(owner, 2). Roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct W22O {
    u8 unk0[0x9E4];
    f32 unk9E4;
    u8 unk9E8[0xA10 - 0x9E8];
    f32 unkA10;
    u8 unkA14[0xA94 - 0xA14];
    u32 unkA94;
    u8 unkA98[0xA9C - 0xA98];
    f32 unkA9C;
    u8 unkAA0[0xAB0 - 0xAA0];
    u8 unkAB0[16];
    u8 unkAC0[0xAD0 - 0xAC0];
    CVector_ENM_DAY unkAD0;
    CVector_ENM_DAY unkAE0;
};
struct W22S { u8 unk0[0x80]; f32 unk80; f32 unk84; f32 unk88; u32 unk8C; u32 unk90; u8 unk94[0xA0 - 0x94]; u8 unkA0[16]; };
extern "C" extern const CVector_ENM_DAY D_007C2DD0;
extern "C" W22O* func_00164070(void* a);
extern "C" CVector_ENM_DAY func_008CF260(void* dst, const CVector_ENM_DAY& src);
extern "C" void func_008E2E80(void* o, s32 a);
extern "C" void EnmSpinnerBase_CStateMove2Points_vfunc04_ENM_DAY(W22S* self) {
    W22O* o = func_00164070(self);
    self->unk8C = 0;
    self->unk84 = o->unkA9C;
    self->unk80 = o->unk9E4;
    if (!o->unkA94) {
        func_008CF260(self->unkA0, o->unkAE0);
        o->unkA94 = 1;
    } else {
        func_008CF260(self->unkA0, o->unkAD0);
        o->unkA94 = 0;
    }
    self->unk88 = self->unk80;
    self->unk90 = 0;
    if (o->unkA10 == 90.0f || o->unkA10 == 270.0f) self->unk90 = 1;
    func_008CF260(o->unkAB0, D_007C2DD0);
    func_008E2E80(o, 2);
}
