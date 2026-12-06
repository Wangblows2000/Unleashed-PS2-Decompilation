#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) {
    func_001F9760(this, &o);
}
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct P92CBB0 { u8 pad0[0xC]; f32 unkC; };
struct O92CBB0 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    u8 pad530[0x548 - 0x530];
    s32 unk548;
    u8 pad54C[0xAA0 - 0x54C];
    s32 unkAA0;
    u8 padAA4[0xAB0 - 0xAA4];
    f32 unkAB0;
    u8 padAB4[4];
    f32 unkAB8;
    u8 padABC[4];
    CVector_ENM_DAY unkAC0;
    u8 padAD0[0xB10 - 0xAD0];
    P92CBB0* unkB10;
};
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void Vec3_Normalize(CVector_ENM_DAY* v);
extern "C" s32 func_00279020(O92CBB0* o, CVector_ENM_DAY* v);
extern "C" s32 func_00279060(O92CBB0* o, s32 a, s32 b, s32 c);
extern "C" void func_0092CAF0(O92CBB0* o);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY& v);
static inline const CVector_ENM_DAY* Addr(const CVector_ENM_DAY& r) { return &r; }
static inline bool IsNear(const CVector_ENM_DAY& a, O92CBB0* self) {
    return func_001F93A0(CVector_ENM_DAY(Addr(func_008D0AE0(a, self->unkAC0)))) <= 0.29999998f;
}
extern "C" void func_0092CBB0(O92CBB0* self) {
    CVector_ENM_DAY v = func_008D0AE0(self->unkAC0, self->unk520);
    v.y = 0.0f;
    Vec3_Normalize(&v);
    self->unk548 += func_00279060(self, self->unk548, func_00279020(self, &v), 0x222);
    func_0092CAF0(self);
    {
        CVector_ENM_DAY a(self->unk520);
        a.y = self->unkAC0.y;
        if (IsNear(a, self)) {
            self->unkAA0 = 1;
        }
    }
    self->unkAB0 = self->unkAA0 ? 0.0f : v.x * self->unkB10->unkC;
    self->unkAB8 = self->unkAA0 ? 0.0f : v.z * self->unkB10->unkC;
}
