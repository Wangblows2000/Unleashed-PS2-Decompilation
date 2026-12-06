#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(const C_008621F8& o);
    C_008621F8(const C_008621F8* in);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* out, const C_008621F8* in);
inline C_008621F8::C_008621F8(const C_008621F8& o) {
    func_001F9760(this, &o);
}
inline C_008621F8::C_008621F8(const C_008621F8* in) {
    func_001F9760(this, in);
}
struct P92CBB0 { u8 pad0[0xC]; f32 unkC; };
struct O92CBB0 {
    u8 pad0[0x520];
    C_008621F8 unk520;
    u8 pad530[0x548 - 0x530];
    s32 unk548;
    u8 pad54C[0xAA0 - 0x54C];
    s32 unkAA0;
    u8 padAA4[0xAB0 - 0xAA4];
    f32 unkAB0;
    u8 padAB4[4];
    f32 unkAB8;
    u8 padABC[4];
    C_008621F8 unkAC0;
    u8 padAD0[0xB10 - 0xAD0];
    P92CBB0* unkB10;
};
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" void Vec3_Normalize(C_008621F8* v);
extern "C" s32 func_00279020(O92CBB0* o, C_008621F8* v);
extern "C" s32 func_00279060(O92CBB0* o, s32 a, s32 b, s32 c);
extern "C" void func_0092CAF0(O92CBB0* o);
extern "C" f32 func_001F93A0(const C_008621F8& v);
static inline const C_008621F8* Addr(const C_008621F8& r) { return &r; }
static inline bool IsNear(const C_008621F8& a, O92CBB0* self) {
    return func_001F93A0(C_008621F8(Addr(func_008D0AE0(a, self->unkAC0)))) <= 0.29999998f;
}
extern "C" void func_0092CBB0(O92CBB0* self) {
    C_008621F8 v = func_008D0AE0(self->unkAC0, self->unk520);
    v.y = 0.0f;
    Vec3_Normalize(&v);
    self->unk548 += func_00279060(self, self->unk548, func_00279020(self, &v), 0x222);
    func_0092CAF0(self);
    {
        C_008621F8 a(self->unk520);
        a.y = self->unkAC0.y;
        if (IsNear(a, self)) {
            self->unkAA0 = 1;
        }
    }
    self->unkAB0 = self->unkAA0 ? 0.0f : v.x * self->unkB10->unkC;
    self->unkAB8 = self->unkAA0 ? 0.0f : v.z * self->unkB10->unkC;
}
