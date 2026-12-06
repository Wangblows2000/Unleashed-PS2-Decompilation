#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern "C" void* func_000D6BD0(unsigned int n);
extern void* D_00872F58;
extern s32 D_00872FCC;
extern s32 D_00873000;
extern u32 D_00872968;
extern void* D_008731BC;
extern "C" char D_007C2DC0[];
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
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
struct V3 { f32 x, y, z, w; };
struct B0 { u8 pad[0x20]; };
struct B1 { u8 pad[0x10]; };
struct O910400 : public B0, public B1 {
    u8 pad30[0x4D0 - 0x30];
    u8 unk4D0[0x50];
    V3 unk520;
    V3 unk530;
    u8 pad540[0xA94 - 0x540];
    void* coll;
    CC_hkpCapsuleShape* shape;
    const V3& GetA() { return unk520; }
    const V3& GetB() { return unk530; }
};
struct CC_CCharacterProxy {
    u8 raw[0x1B0];
    CC_CCharacterProxy(B1* owner, CC_hkpCapsuleShape* shape, const V3& a, const V3& b, s32 c, const CVector_ENM_DAY& d);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(s32 a); };
struct CC_001FE9D0 { u8 b[0x10]; CC_001FE9D0(s32 a, s32 b); };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
extern "C" s32 func_001FEE70(const CC_001FE730& a, const CC_001FE9D0& b);
extern "C" void func_00201C50(void* obj, s32 flags, void* g);
extern "C" void func_00213000(void* obj, f32 v);
extern "C" void func_002115A0(void* obj, const CVector_ENM_DAY& v);
extern "C" void func_00211700(void* obj, const char* s);
extern "C" void func_0023AD20(O910400* o);
extern "C" void func_0023AD70(O910400* o, const CO_008D2510_008D3660& name, CC_hkpCapsuleShape* shape, s32 f, void* xf);
extern "C" void func_00910400(O910400* self) {
    if (self->shape == 0) {
        V4 a(0.0f, 1.2f, 0.0f, 0.0f);
        V4 b(0.0f, 1.7f, 0.0f, 0.0f);
        self->shape = new CC_hkpCapsuleShape(1.2f, a, b);
        s32 f = func_001FEE70(CC_001FE730(D_00872FCC), CC_001FE9D0(0xB, 0xD));
        self->coll = new CC_CCharacterProxy(self, self->shape, self->GetA(), self->GetB(), f, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00201C50(self->coll, 0x2002, D_008731BC);
        func_00213000(self->coll, 0.1f);
        func_002115A0(self->coll, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00211700(self->coll, D_007C2DC0);
        func_0023AD20(self);
        func_0023AD70(self, CO_008D2510_008D3660(D_00872968), self->shape, D_00872FCC, self->unk4D0);
        func_0023AD70(self, CO_008D2510_008D3660(D_00872968), self->shape, D_00873000, self->unk4D0);
    }
}
