#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FCC;
extern void* D_008731BC;
extern "C" char D_007C2DC0[];
extern "C" char D_007A7090[];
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
struct O8CEEB0 : public B0, public B1 {
    u8 pad30[0x520 - 0x30];
    V3 unk520;
    V3 unk530;
    u8 pad540[0xA60 - 0x540];
    CC_hkpCapsuleShape* shape;
    void* coll;
    const V3& GetA() { return unk520; }
    const V3& GetB() { return unk530; }
};
struct CC_CCharacterProxy {
    u8 raw[0x1B0];
    CC_CCharacterProxy(B1* owner, CC_hkpCapsuleShape* shape, const V3& a, const V3& b, s32 c, const char* d);
};
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
extern "C" s32 func_001FEF90(void* g, const CC_001FE690& a, const CC_001FE960& b);
extern "C" void func_00201C50(void* obj, s32 flags, void* g);
extern "C" void func_00213000(void* obj, f32 v);
extern "C" void func_002115A0(void* obj, const CVector_ENM_DAY& v);
extern "C" void func_00211700(void* obj, const char* s);
extern "C" void func_008CEEB0(O8CEEB0* self, f32 a, f32 b) {
    if (self->coll == 0) {
        V4 p0(0.0f, a, 0.0f, 0.0f);
        V4 p1(0.0f, b - a, 0.0f, 0.0f);
        self->shape = new CC_hkpCapsuleShape(a, p0, p1);
        s32 f = func_001FEF90(D_00872FCC, CC_001FE690(), CC_001FE960(0x13));
        self->coll = new CC_CCharacterProxy(self, self->shape, self->GetA(), self->GetB(), f, D_007A7090);
        func_00201C50(self->coll, 0x2002, D_008731BC);
        func_00213000(self->coll, 0.1f);
        func_002115A0(self->coll, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00211700(self->coll, D_007C2DC0);
    }
}
