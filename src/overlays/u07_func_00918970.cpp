#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FA4;
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct RcBase { virtual ~RcBase(); };
struct CC_hkpCapsuleShape : RcBase {
    u16 sz;
    s16 ref;
    u8 raw[0x38];
    CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(const void* a); ~CO_008D2510_008D3660(); };
struct M918970 { u8 b[0x40]; };
struct S918970 {
    u8 p0[0x1B4];
    CC_hkpCapsuleShape* u1B4;
    u8 p1B8[0x1F0 - 0x1B8];
    u8 u1F0[0x40];
    u8 u230[0x40];
    u8 u270[0x40];
    u8 u2B0[0x40];
    s32 u2F0;
    u8 p2F4[0x328 - 0x2F4];
    f32 u328;
};
extern "C" u8 D_009445C0[];
extern "C" void func_0023AF60(S918970* s, s32 h);
extern "C" void func_001FA500(M918970* m, void* a, void* b);
extern "C" void Matrix4_Multiply_InPlace(M918970* m, void* a);
extern "C" s32 func_0023AD70(S918970* s, const CO_008D2510_008D3660& n, CC_hkpCapsuleShape* p, void* d, M918970* m);
extern "C" void func_001FA0A0(void* m);
extern "C" void func_001FA090(void* m, f32 x, f32 y, f32 z);
extern "C" void func_001F9EC0(void* m, s32 a);
extern "C" void func_001F9D10(void* m, const CVector_ENM_DAY& v);
extern "C" void func_00918970(S918970* s, f32 r) {
    func_0023AF60(s, s->u2F0);
    CC_hkpCapsuleShape* p = s->u1B4;
    if (p) {
        if (p->sz) {
            if (--p->ref == 0) delete p;
        }
    }
    s->u328 = r;
    s->u1B4 = new CC_hkpCapsuleShape(0.4f, V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, s->u328, 0.0f, 0.0f));
    M918970 m;
    func_001FA500(&m, s->u1F0, s->u230);
    Matrix4_Multiply_InPlace(&m, s->u270);
    s->u2F0 = func_0023AD70(s, CO_008D2510_008D3660(D_009445C0), s->u1B4, D_00872FA4, &m);
    func_001FA0A0(s->u2B0);
    func_001FA090(s->u2B0, 0.2f, 1.0f, 0.2f);
    func_001F9EC0(s->u2B0, 0x4000);
    func_001F9D10(s->u2B0, CVector_ENM_DAY(0.0f, r, 0.0f));
}
