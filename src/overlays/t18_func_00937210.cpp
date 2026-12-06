#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct V937210 { f32 x, y, z, w; V937210(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* D_00872F58;
extern "C" void* D_00872FAC;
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
    CC_hkpCapsuleShape(const V937210& b, const V937210& a, f32 k);
};
struct B1_937210 { u8 pad0[0x20]; };
struct B2_937210 { u8 pad0[0x10]; };
struct CC_CCharacterProxy {
    u8 raw[0x1B0];
    CC_CCharacterProxy(B2_937210* owner, CC_hkpCapsuleShape* s, void* p, void* r, void* m, const CVector_ENM_DAY& v);
};
struct O937210 : B1_937210, B2_937210 {
    u8 pad30[0x520 - 0x30];
    u8 unk520[0x10];
    u8 unk530[0x624 - 0x530];
    CC_hkpCapsuleShape* unk624;
    CC_CCharacterProxy* unk628;
    void* P520() { return unk520; }
    void* P530() { return unk530; }
};
extern "C" void func_00213000(CC_CCharacterProxy* p, f32 t);
extern "C" f32 func_00213010(CC_CCharacterProxy* p);
extern "C" void func_002115A0(CC_CCharacterProxy* p, const CVector_ENM_DAY& v);
extern "C" void func_00211700(CC_CCharacterProxy* p, void* m);
extern "C" void func_00937210(O937210* self) {
    if (self->unk628 == 0) {
        self->unk624 = new CC_hkpCapsuleShape(V937210(0.0f, 0.2f, 0.0f, 0.0f), V937210(0.0f, 1.5f, 0.0f, 0.0f), 0.3f);
        void* m = D_00872FAC;
        self->unk628 = new CC_CCharacterProxy(self, self->unk624, self->P520(), self->P530(), m, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00213000(self->unk628, 0.1f);
        func_002115A0(self->unk628, CVector_ENM_DAY(0.0f, 1.0f + func_00213010(self->unk628), 0.0f));
        func_00211700(self->unk628, D_007C2DC0);
    }
}
