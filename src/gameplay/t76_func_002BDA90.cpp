#include "common.h"
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct V { char b[16]; } __attribute__((aligned(16)));
extern "C" s32 D_00872F58;
extern "C" s32 D_00872F48;
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DC0[];
extern "C" void* func_00552A30(s32 pool, u32 n, s32 tag);
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void* func_001ECFA0(s32 a);
extern "C" void* func_001FE690(V* v);
extern "C" void* Bitset128_ConstructWithBit(V* v, s32 n);
extern "C" void* func_001FEE70(void* a, void* b);
class CC_hkpBoxShape {
public:
    char pad[0x30];
    CC_hkpBoxShape(const V4& a, f32 f);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((char*)p + 4) = n;
        return p;
    }
};
class CC_00201EC0 {
public:
    char pad[0x8];
    CC_00201EC0(void* a, CC_hkpBoxShape* b, void* c, void* d, void* e);
};
struct S { CC_hkpBoxShape* p0; CC_00201EC0* p4; };
extern "C" void func_002BDA90(S* s, f32 x, f32 y, f32 z) {
    V4 v(x, y, z, 0.0f);
    V b;
    V a;
    s->p0 = new CC_hkpBoxShape(v, 0.0001f);
    s->p4 = new CC_00201EC0(func_001ECFA0(D_00872F48), s->p0, D_007C2DD0, D_007C2DC0, func_001FEE70(func_001FE690(&a), Bitset128_ConstructWithBit(&b, 0x27)));
}
