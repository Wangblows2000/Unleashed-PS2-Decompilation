// near miss: 15/76, alloc result kept in a1 not a0; one extra daddu
#include "common.h"
struct B16 { u8 b[16]; B16() {} };
struct V4_3C { f32 x, y, z, w; V4_3C(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void*, s32, s32);
static inline void* heapNew(u32 n) {
    void* p = func_00552A30(D_00872F58, n, 0x26);
    ((u16*)p)[2] = n;
    return p;
}
class CC_hkpCylinderShape {
public:
    char pad[0x60];
    CC_hkpCylinderShape(const V4_3C& a, const V4_3C& b, f32 r, f32 q);
    static void* operator new(u32 n) { return heapNew(n); }
};
class UnkVirt_003C35A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* k); };
struct S3C {
    char pad0[0xC0];
    char oC0[0x19C - 0xC0];
    f32 f19C;
    CC_hkpCylinderShape* p1A0;
};
extern "C" void func_00108E40(S3C*, f32, f32, f32);
extern "C" UnkVirt_003C35A0* func_001090D0(S3C*, s32);
extern "C" void func_00215630(UnkVirt_003C35A0*, s32);
extern "C" void func_002152F0(UnkVirt_003C35A0*, void*);
extern "C" void* func_001FE7A0(B16*, s32, s32);
extern "C" void* func_001FE6E0(B16*);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_003C35A0(S3C* s) {
    s->p1A0 = new CC_hkpCylinderShape(V4_3C(0.0f, 0.0f, 0.0f, 0.0f), V4_3C(0.0f, s->f19C, 0.0f, 0.0f), 0.25f, 0.05f);
    func_00108E40(s, 1.0f, 0.5f, 0.4f);
    func_00215630(func_001090D0(s, 0), 0);
    UnkVirt_003C35A0* o = func_001090D0(s, 0);
    void* a = func_001FE7A0(&B16(), 0x27, 0xB);
    o->v3(func_001FEE70(a, func_001FE6E0(&B16())));
    func_002152F0(func_001090D0(s, 0), s->oC0);
}
