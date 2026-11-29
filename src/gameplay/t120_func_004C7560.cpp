#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct H { int v; };
struct T3 { f32 a, b, c; };
struct S4C { char pad[0xC0]; u8 mC0[0xDC]; s32 m19C; char pad2[0x20]; s32 m1C0; char pad3[0xC]; u8 m1D0[0x10]; u8 m1E0[0x10]; f32 m1F0; char pad4[0xC]; f32 m200, m204, m208; char pad5[4]; u8 m210[0x40]; s32 m250; };
extern "C" {
void* func_001ECFA0(void*);
void func_00201E80(H*, void*);
void func_001FA490(void*, void*);
V func_001F9D00(void*);
V func_001F9CF0(void*);
V func_0016F6D0(const V&, f32);
V func_000DB420(void*, const V&);
V func_000ED300(const V&, const V&);
int func_00201E90(H*, V*, V*, V*, V*, int);
f32 func_001F94F0(V*, V*);
void func_001F9D70(void*, const V&);
void func_004C77D0(S4C*, void*, f32, f32);
void func_004C78F0(S4C*, s32, void*, void*);
extern void* D_00872F48;
extern T3 D_00803964[];
extern V D_007C2DD0;
}
static inline V fwd(void* c, f32 k) {
    V t = func_001F9D00(c);
    return func_000ED300(t, func_0016F6D0(func_001F9CF0(c), k));
}
extern "C" void func_004C7560(S4C* s) {
    H h;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    f32 r = D_00803964[s->m19C].b;
    V p = func_001F9D00(s->mC0);
    V q = func_000ED300(p, func_0016F6D0(func_001F9CF0(s->mC0), r));
    V a;
    V b;
    if (func_00201E90(&h, &a, &b, &p, &q, s->m250)) {
        func_000DB420(s->m1D0, a);
        func_000DB420(s->m1E0, b);
        s->m1F0 = func_001F94F0(&p, &a);
        s->m1C0 = 1;
    } else {
        func_000DB420(s->m1D0, q);
        func_000DB420(s->m1E0, D_007C2DD0);
        s->m1F0 = r;
        s->m1C0 = 0;
    }
    func_004C77D0(s, s->mC0, s->m1F0, r);
    func_004C78F0(s, s->m1C0, s->m1D0, s->m1E0);
    f32 hy = 0.5f * s->m1F0;
    f32 hx = 0.5f * D_00803964[s->m19C].a;
    func_001FA490(s->m210, s->mC0);
    func_001F9D70(s->m210, func_000ED300(func_001F9D00(s->mC0), func_0016F6D0(func_001F9CF0(s->mC0), hy)));
    s->m200 = hx;
    s->m204 = hy;
    s->m208 = hx;
}
