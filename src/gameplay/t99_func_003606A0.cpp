#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct P { char pad[0x114]; void* f114; };
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_008733AC;
extern char* D_00871B04;
extern "C" V D_007C2DD0;
extern "C" P* func_00164070();
struct S36 { char pad[0x78]; s32 w78; f32 f7C; };
extern "C" void func_00360EB0(S36*);
extern "C" s32 func_00182E50(P*);
extern "C" void func_0016E2C0(P*, s32);
extern "C" V func_00183250(P*);
extern "C" f32 func_0017F480(P*);
extern "C" void func_001F9840(V*, const V&, f32, f32);
extern "C" void func_001832D0(P*, const V&);
extern "C" s32 func_0016E260(P*);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_0016E760(P*, void*);
extern "C" void func_000D2760(void*, s32);
static inline f32 prm(P* t, s32 id) {
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(t->f114, &i, &f, id)) r = f * func_00167660(i);
    else r = D_008733AC;
    return r;
}
extern "C" void func_003606A0(S36* s) {
    P* pl = func_00164070();
    func_00360EB0(s);
    switch (s->w78) {
    case 0:
        if (func_00182E50(pl)) {
            func_0016E2C0(pl, 0x94);
            s->w78 = 1;
        }
        break;
    case 1: {
        {
            V v = func_00183250(pl);
            func_001F9840(&v, D_007C2DD0, 6.0f, func_0017F480(pl));
            func_001832D0(pl, v);
        }
        s->f7C += func_0017F480(pl);
        if (s->f7C <= prm(pl, 0x30)) break;
        if (func_0016E260(pl)) {
            func_0016E2C0(pl, 0x95);
            s->w78 = 2;
            func_001832D0(pl, D_007C2DD0);
        }
        break;
    }
    case 2:
        if (func_0016E260(pl)) {
            struct { s32 a; s32 b; s32 c; } str;
            func_000DCC90(&str, D_00871B04);
            func_0016E760(pl, &str);
            func_000D2760(&str, -1);
        }
        break;
    }
}
