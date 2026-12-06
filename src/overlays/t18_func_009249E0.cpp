#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct O9249E0 {
    u8 pad0[0xCC];
    f32 unkCC;
    u8 padD0[0x594 - 0xD0];
    void* unk594;
    u8 pad598[0x9A8 - 0x598];
    s32 unk9A8;
    u8 pad9AC[4];
    CVector_ENM_DAY unk9B0;
    CVector_ENM_DAY unk9C0;
    f32 unk9D0;
    f32 unk9D4;
    u8 pad9D8[0xA00 - 0x9D8];
    s32 unkA00;
    s32 unkA04;
    u8 padA08[0xC84 - 0xA08];
    s32 unkC84;
    u8 padC88[0xC94 - 0xC88];
    s32 unkC94;
    u8 padC98[0xCA0 - 0xC98];
    CVector_ENM_DAY unkCA0;
    u8 padCB0[0xCC0 - 0xCB0];
    CVector_ENM_DAY unkCC0;
    u8 padCD0[0x15D4 - 0xCD0];
    s32 unk15D4;
    u16 unk15D8;
};
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" f32 func_001EC4E0(f32 r);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
extern "C" f32 SetObjectCharacter_vfunc01(O9249E0* self);
extern "C" void func_0091FE20(O9249E0* self, const CVector_ENM_DAY& v, f32 s);
extern "C" void func_009249E0(O9249E0* self) {
    self->unk9A8 = 0;
    func_008CF260(&self->unk9B0, self->unkCC0);
    func_008CF260(&self->unk9C0, CVector_ENM_DAY(0.0f, 0.0f, -20.0f));
    self->unk9D0 = 0.0f;
    self->unk9D4 = func_001EC4E0((f32)(u32)self->unk15D8);
    self->unkA04 = 0;
    self->unkA00 = 30;
    self->unkC94 = 0;
    if (self->unk594) {
        func_0039C9E0(self->unk594, 0xB, 1, 0, 0.1f);
        self->unkCC = 1.0f;
    }
    if (self->unk15D4 == 1) {
        self->unk9A8 = 1;
        self->unk9D0 = self->unk9D4 - 4.0f * SetObjectCharacter_vfunc01(self);
        func_0091FE20(self, CVector_ENM_DAY(&self->unkCA0), 180.0f);
        self->unkC84 = 1;
    }
}
