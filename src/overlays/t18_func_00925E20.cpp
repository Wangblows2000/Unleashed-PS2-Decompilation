#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct O925E20 {
    u8 pad0[0xCC];
    f32 unkCC;
    u8 padD0[0x594 - 0xD0];
    void* unk594;
    u8 pad598[0x9A8 - 0x598];
    s32 unk9A8;
    u8 pad9AC[4];
    CVector_ENM_DAY unk9B0;
    f32 unk9C0;
    f32 unk9C4;
    f32 unk9C8;
    u8 pad9CC[0xA24 - 0x9CC];
    s32 unkA24;
    s32 unkA28;
    u8 padA2C[0xA7C - 0xA2C];
    f32 unkA7C;
    u8 padA80[0xC94 - 0xA80];
    s32 unkC94;
    u8 padC98[0xCC0 - 0xC98];
    CVector_ENM_DAY unkCC0;
    u8 padCD0[0xD2C - 0xCD0];
    s32 unkD2C;
    u8 padD30[0x16F4 - 0xD30];
    s32 unk16F4;
    s32 unk16F8;
    u8 pad16FC[0x1770 - 0x16FC];
    CVector_ENM_DAY unk1770;
    CVector_ENM_DAY unk1780;
};
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
extern "C" f32 func_0039C0D0(void* p);
extern "C" f32 SetObjectCharacter_vfunc01(O925E20* self);
extern "C" void func_00921910(O925E20* self, f32 k, const CVector_ENM_DAY& a, f32 s, const CVector_ENM_DAY& b, s32 c, s32 d);
extern "C" void func_00925E20(O925E20* self) {
    self->unkD2C = 0;
    self->unkC94 = 0;
    if (self->unk594) {
        func_0039C9E0(self->unk594, 6, 0, 0, 0.2f);
        self->unkCC = 1.0f;
    }
    self->unk9A8 = 0;
    func_008CF260(&self->unk9B0, self->unkCC0);
    f32 z = self->unkA7C;
    self->unk9C0 = 0.0f;
    self->unk9C4 = 0.0f;
    self->unk9C8 = z;
    self->unkA28 = self->unkA24 = (s32)(func_0039C0D0(self->unk594) - 10.0f);
    f32 k = 30.0f * SetObjectCharacter_vfunc01(self);
    func_00921910(self, k, CVector_ENM_DAY(&self->unk1770), 1.0f, CVector_ENM_DAY(&self->unk1780), 0, 0);
    self->unk16F8 = self->unk16F4;
    self->unk16F4 = 1;
}
