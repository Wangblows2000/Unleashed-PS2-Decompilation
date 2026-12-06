#include "common.h"
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct Tm { char b[0x10]; };
class UnkVirt_003C3980 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a);
};
struct S {
    char pad0[0xC0];
    char mC0[0x19C - 0xC0];
    f32 f19C;
    void* p1A0;
};
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void*, u32, s32);
extern "C" void* hkpCylinderShape_Construct(void*, const V4&, const V4&, f32, f32);
extern "C" void func_00108E40(S*, void*, f32, f32, f32);
extern "C" UnkVirt_003C3980* func_001090D0(S*, int);
extern "C" Tm* func_001FE730(Tm*, int);
extern "C" Tm* func_001FE6E0(Tm*);
extern "C" void* func_001FEE70(Tm*, Tm*);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_003C3980(S* s) {
    void* q = func_00552A30(D_00872F58, 0x60, 0x26);
    *(s16*)((char*)q + 4) = 0x60;
    if (q) {
        V4 b(-s->f19C, 0.0f, 0.0f, 0.0f);
        V4 a(0.0f, 0.0f, 0.0f, 0.0f);
        q = hkpCylinderShape_Construct(q, a, b, 0.06f, 0.05f);
    }
    s->p1A0 = q;
    func_00108E40(s, q, 1.0f, 0.5f, 0.4f);
    UnkVirt_003C3980* o = func_001090D0(s, 0);
    Tm a, b;
    o->v3(func_001FEE70(func_001FE730(&a, 0x29), func_001FE6E0(&b)));
    func_002152F0(func_001090D0(s, 0), s->mC0);
}
