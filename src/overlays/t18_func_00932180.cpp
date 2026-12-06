#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V932180 { f32 x, y, z, w; V932180(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct S932180 { f32 v[4]; };
extern "C" void* D_00872F58;
extern "C" void* D_00872FCC;
extern "C" void* D_008731BC;
extern "C" u8 D_007A7090[];
extern "C" u8 D_007C2DC0[];
extern "C" u8* func_00552A30(void* heap, u32 n, s32 tag);
struct CC_hkpCapsuleShape {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x40 - 6];
    static void* operator new(unsigned int n) {
        u8* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)(p + 4) = n;
        return p;
    }
    CC_hkpCapsuleShape(const V932180& b, const V932180& a, f32 k);
};
struct B1_932180 { u8 pad0[0x20]; };
struct B2_932180 { u8 pad0[0x10]; };
struct CC_CCharacterProxy {
    u8 raw[0x1B0];
    CC_CCharacterProxy(B2_932180* owner, CC_hkpCapsuleShape* s, void* p, void* r, void* m, void* name);
};
struct O932180 : B1_932180, B2_932180 {
    u8 pad30[0x520 - 0x30];
    u8 unk520[0x10];
    u8 unk530[0xA70 - 0x530];
    CC_CCharacterProxy* unkA70;
    CC_hkpCapsuleShape* unkA74;
    void* P520() { return unk520; }
    void* P530() { return unk530; }
};
extern "C" void* func_001FE690(S932180* out);
extern "C" void* Bitset128_ConstructWithBit(S932180* out, s32 a);
extern "C" void* func_001FEF90(void* a, void* b, void* c);
extern "C" void func_00201C50(CC_CCharacterProxy* p, s32 a, void* b);
extern "C" void func_00213000(CC_CCharacterProxy* p, f32 t);
extern "C" void func_002115A0(CC_CCharacterProxy* p, const CVector_ENM_DAY& v);
extern "C" void func_00211700(CC_CCharacterProxy* p, void* m);
extern "C" void func_00932180(O932180* self) {
    if (self->unkA70 == 0) {
        V932180 b(0.0f, 1.5f, 0.0f, 0.0f);
        V932180 a(0.0f, 0.95f, 0.0f, 0.0f);
        S932180 t1;
        S932180 t2;
        void* r = func_001FE690(&t1);
        void* m = func_001FEF90(D_00872FCC, r, Bitset128_ConstructWithBit(&t2, 0x13));
        self->unkA74 = new CC_hkpCapsuleShape(b, a, 0.8f);
        self->unkA70 = new CC_CCharacterProxy(self, self->unkA74, self->P520(), self->P530(), m, D_007A7090);
        func_00201C50(self->unkA70, 0x2002, D_008731BC);
        func_00213000(self->unkA70, 0.1f);
        func_002115A0(self->unkA70, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00211700(self->unkA70, D_007C2DC0);
    }
}
