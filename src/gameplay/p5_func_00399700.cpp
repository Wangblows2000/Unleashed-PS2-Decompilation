#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector();
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
inline CVector::CVector() { func_001F94C0(this); }
struct M399 { f32 m[16]; };
struct H399 { char pad[4]; s16 sz; };
struct VC399 { f32 x, y, z; s32 w; };
class O399 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct S399 {
    char pad0[0xC0];
    char aC0[0x1A4 - 0xC0];
    char a1A4[0x1DC - 0x1A4];
    H399* p1DC;
};
extern "C" char D_007EF878[];
extern void* D_00872F58;
extern s32 D_00872FA0;
extern f32 D_008711E0;
extern "C" void func_003D7DF0(void* a, char* name, M399* m, s32 b);
extern "C" H399* func_00552A30(void* h, s32 sz, s32 tag);
extern "C" H399* hkpBoxShape_Construct(H399* o, VC399* c, f32 f);
extern "C" void func_00108E40(S399* s, H399* p, f32 a, f32 b, f32 c);
extern "C" O399* func_001090D0(S399* s, s32 a);
extern "C" void func_002152F0(O399* o, void* m);
extern "C" void func_00399700(S399* self) {
    CVector v;
    M399 m;
    func_003D7DF0(self->a1A4, D_007EF878, &m, 0);
    v.x = 2.0f * (0.5f * m.m[0]);
    v.y = 2.0f * (0.5f * m.m[5]);
    v.z = 0.5f * m.m[10];
    H399* o = func_00552A30(D_00872F58, 0x30, 0x26);
    o->sz = 0x30;
    if (o) {
        VC399 c;
        c.x = v.x; c.y = v.y; c.z = v.z; c.w = 0;
        o = hkpBoxShape_Construct(o, &c, D_008711E0);
    }
    self->p1DC = o;
    func_00108E40(self, o, 1.0f, 0.5f, 0.4f);
    func_001090D0(self, 0)->v3(D_00872FA0);
    func_002152F0(func_001090D0(self, 0), self->aC0);
}
