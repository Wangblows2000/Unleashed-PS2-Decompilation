#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct M { u8 b[0x40]; };
struct CC_001FE860 { u8 b[0x10]; CC_001FE860(s32 a, s32 b, s32 c); };
struct CC_001FE6E0 { u8 b[0x10]; CC_001FE6E0(); };
class O {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(s32 f);
};
extern void* D_00872F58;
extern "C" u8 D_007C2DD0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCapsuleShape_Construct(H* p, const V4& a, const V4& b, f32 r);
extern "C" s32 func_001FEE70(const CC_001FE860& a, const CC_001FE6E0& b);
extern "C" void func_00215630(O* o, s32 v);
extern "C" void func_002153F0(O* o, void* v);
extern "C" void func_002152F0(O* o, M* v);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA0D0(void* m, f32 x, f32 y, f32 z);
struct S { u8 p0[0xC0]; M uC0; u8 p100[0x1D4 - 0x100]; void* u1D4; };
extern "C" void func_00108E40(S* s, void* p, f32 a, f32 b, f32 c);
extern "C" O* func_001090D0(S* s, s32 i);
extern "C" void func_0099A430(S* s) {
    M m;
    H* p = func_00552A30(D_00872F58, 0x40, 0x26);
    p->sz = 0x40;
    if (p) {
        V4 b(0.0f, 0.0f, 0.0f, 0.0f);
        V4 a(0.0f, 0.0f, 0.0f, 0.0f);
        p = (H*)hkpCapsuleShape_Construct(p, a, b, 0.0f);
    }
    s->u1D4 = p;
    func_00108E40(s, p, 1.0f, 0.5f, 0.4f);
    func_00215630(func_001090D0(s, 0), 1);
    func_001090D0(s, 0)->v3(func_001FEE70(CC_001FE860(0x23, 0x12, 8), CC_001FE6E0()));
    func_002153F0(func_001090D0(s, 0), D_007C2DD0);
    func_001FA490(&m, &s->uC0);
    func_001FA0D0(&m, 0.0f, 0.5f, 0.0f);
    func_002152F0(func_001090D0(s, 0), &m);
}
