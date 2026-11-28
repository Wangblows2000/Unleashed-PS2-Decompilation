#include "common.h"
struct V3 { f32 x, y, z; };
class UnkVirt_00243870 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
extern "C" UnkVirt_00243870* D_00872CAC;
extern "C" void func_000D7990(V3* out, void* a, void* b);
extern "C" s32 func_00516560(V3* v, f32 f, void* p);
struct S243870 { char pad[0x21]; u8 f21; char p1[0x0A]; char o2c[0x40]; char o6c[0x94]; char o100[0x68]; f32 f168; char o16c[0xC]; f32 f178; };
extern "C" bool func_00243870(S243870* s) {
    V3 a;
    func_000D7990(&a, &s->o16c, &s->o2c);
    func_000D7990(&a, &a, &s->o6c);
    void* p;
    if (s->f21 & 1) p = &s->o100; else p = D_00872CAC->v7();
    V3 b = a;
    return func_00516560(&b, s->f178, p) == 0x10;
}
