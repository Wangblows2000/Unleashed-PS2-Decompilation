#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FCC;
extern void* D_00872F98;
extern void* D_008731BC;
extern "C" char D_007C2DD0[];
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
struct B0 { u8 pad[0x20]; };
struct B1 { u8 pad[0x10]; };
struct O8D5100 : public B0, public B1 {
    u8 pad30[0xA30 - 0x30];
    CC_hkpCapsuleShape* shape;
    void* coll;
};
struct CC_CCharacterProxy {
    u8 raw[0x1B0];
    CC_CCharacterProxy(B1* owner, CC_hkpCapsuleShape* shape, const char* a, const char* b, s32 c, const char* d);
};
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(void* g); };
struct CC_001FE9D0 { u8 b[0x10]; CC_001FE9D0(s32 a, s32 b); };
extern "C" s32 func_001FEF90(void* g, const CC_001FE730& a, const CC_001FE9D0& b);
extern "C" void func_00201C50(void* obj, s32 flags, void* g);
extern "C" void func_00213000(void* obj, f32 v);
extern "C" void func_002115A0(void* obj, const CVector_ENM_DAY& v);
extern "C" void func_00211700(void* obj, const char* s);
extern "C" void func_008D5100(O8D5100* self) {
    self->shape = new CC_hkpCapsuleShape(0.1f, V4(0.0f, 0.0f, 0.0f, 0.0f), V4(0.0f, 0.0f, 0.3f, 0.0f));
    s32 f = func_001FEF90(D_00872F98, CC_001FE730(D_00872FCC), CC_001FE9D0(0xB, 0xD));
    self->coll = new CC_CCharacterProxy(self, self->shape, D_007C2DD0, D_007C2DC0, f, D_007A7090);
    func_00201C50(self->coll, 0x2002, D_008731BC);
    func_00213000(self->coll, 0.1f);
    func_002115A0(self->coll, CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
    func_00211700(self->coll, D_007C2DC0);
}
