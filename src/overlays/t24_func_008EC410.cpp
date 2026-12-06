#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FCC;
extern void* D_00873000;
struct S8EC410 { u8 raw[0xC]; };
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const S8EC410* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_00517E30(CVector_ENM_DAY* out, const S8EC410* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const S8EC410* in) {
    func_00517E30(this, in);
}
struct Q8EC410 { f32 x, y, z, w; };
extern "C" Q8EC410 func_00516E40(const void* in);
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct CC_hkpCapsuleShape {
    u8 raw[0x40];
    CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct P8EC410 { u8 pad[0x14]; f32 unk14; };
struct O8EC410 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x99C - 0x4D0];
    S8EC410 unk99C;
    u8 unk9A8[0xA3C - 0x9A8];
    P8EC410* unkA3C;
    u8 padA40[0xA60 - 0xA40];
    CC_hkpCapsuleShape* unkA60;
    CC_hkpCapsuleShape* unkA64;
};
extern "C" u32 D_0093ED78[];
extern "C" void func_00277C60(O8EC410* self, s32 a, void* b, CC_hkpCapsuleShape* s, const CVector_ENM_DAY& p, const CVector_ENM_DAY& q, const Q8EC410& r, s32 c);
extern "C" void func_0023AD20(O8EC410* self);
extern "C" void func_0023AD70(O8EC410* self, const CO_008D2510_008D3660& a, CC_hkpCapsuleShape* s, void* b, void* m);
extern "C" void func_0023B0A0(O8EC410* self, s32 a);
extern "C" void func_008EC410(O8EC410* self) {
    self->unkA60 = new CC_hkpCapsuleShape(self->unkA3C->unk14, V4(0.0f, -0.15f, 0.0f, 0.0f), V4(0.0f, -2.0f, 0.0f, 0.0f));
    func_00277C60(self, 6, D_00872FCC, self->unkA60, CVector_ENM_DAY(&self->unk99C), CVector_ENM_DAY(1.0f, 1.0f, 1.0f), func_00516E40(self->unk9A8), 0);
    self->unkA64 = new CC_hkpCapsuleShape(1.1f * self->unkA3C->unk14, V4(0.0f, -0.165f, 0.0f, 0.0f), V4(0.0f, -2.2f, 0.0f, 0.0f));
    func_0023AD20(self);
    {
        CO_008D2510_008D3660 t(D_0093ED78[0]);
        func_0023AD70(self, t, self->unkA64, D_00873000, self->unk4D0);
    }
    func_0023B0A0(self, 1);
}
