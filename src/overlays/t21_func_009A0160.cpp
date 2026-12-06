#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
static inline V4 vy(f32 y) { return V4(0.0f, y, 0.0f, 0.0f); }
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
struct CC_00990B00 { u8 b[0x10]; };
extern "C" void func_00990B00(void* p, const void* d);
extern "C" void func_00991A50(void* p, s32 f);
extern void* D_00872F58;
extern void* D_00872F94;
extern "C" u8 D_009A5710[];
extern "C" u8 D_009A5730[];
extern "C" u8 D_009A5750[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCylinderShape_Construct(H* p, const V4& a, const V4& b, f32 r, f32 q);
extern "C" s32 func_001FEF90(void* w, const CC_001FE690& a, const CC_001FE960& b);
static inline H* mk(H* p, const V4& a, const V4& b) { return (H*)hkpCylinderShape_Construct(p, b, a, 17.0f, 0.05f); }
struct S { u8 p0[0x4D0]; u8 u4D0[0x5C0 - 0x4D0]; void* u5C0; u8 p5C4[0x5EC - 0x5C4]; s32 u5EC; s32 u5F0; s32 u5F4; };
extern "C" void func_0023AD20(S* s);
extern "C" s32 func_0023AD70(S* s, CC_00990B00* l, void* p, s32 f, void* m);
extern "C" void func_0023B0A0(S* s, s32 a);
extern "C" void func_009A0160(S* s) {
    CC_00990B00 l0, l1, l2;
    func_0023AD20(s);
    H* p = func_00552A30(D_00872F58, 0x60, 0x26);
    p->sz = 0x60;
    if (p) {
        V4 b(0.0f, 10.0f, 0.0f, 0.0f);
        V4 a(0.0f, -10.0f, 0.0f, 0.0f);
        p = (H*)hkpCylinderShape_Construct(p, a, b, 17.0f, 0.05f);
    }
    s->u5C0 = p;
    s32 f0 = func_001FEF90(D_00872F94, CC_001FE690(), CC_001FE960(0x10));
    s32 f1 = func_001FEF90(D_00872F94, CC_001FE690(), CC_001FE960(0x12));
    s32 f2 = func_001FEF90(D_00872F94, CC_001FE690(), CC_001FE960(0x23));
    func_00990B00(&l0, D_009A5710);
    s->u5EC = func_0023AD70(s, &l0, s->u5C0, f0, s->u4D0);
    func_00991A50(&l0, -1);
    func_00990B00(&l1, D_009A5730);
    s->u5F0 = func_0023AD70(s, &l1, s->u5C0, f1, s->u4D0);
    func_00991A50(&l1, -1);
    func_00990B00(&l2, D_009A5750);
    s->u5F4 = func_0023AD70(s, &l2, s->u5C0, f2, s->u4D0);
    func_00991A50(&l2, -1);
    func_0023B0A0(s, 1);
}
