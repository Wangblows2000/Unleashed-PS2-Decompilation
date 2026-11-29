#include "common.h"
extern "C" int func_001856C0(void*, int);
extern "C" void func_001856E0(void*, int);
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 D_00872F28;
struct Gl { char pad[0x28]; f32 lim; };
extern "C" Gl* D_00872F48;
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" f32 func_001F93A0(C_0084A2C0*);
extern "C" void func_001E4A80(void*, f32);
extern "C" int func_001E4160(void*);
extern "C" void func_00178640(void*, int);
class B { public: virtual void v0(); char p0[272]; int h; char p1[3940]; f32 w; };
static inline f32 G(B* s, int id) {
    int a; f32 b;
    if (func_00167510(s->h, &a, &b, id)) return b * func_00167660(a);
    return D_00872F28;
}
static inline bool Far(B* s) {
    C_0084A2C0 v = func_00183250(s);
    f32 f = G(s, 0xB4);
    return func_001F93A0(&v) < f;
}
extern "C" int func_001E4020(B* s) {
    if (func_001856C0(s, 0x3D)) {
        if (s->w == 0.0f || s->w + G(s, 0x132) < D_00872F48->lim || Far(s)) {
            func_001E4A80(s, 0.0f);
            func_001856E0(s, 0x3D);
        }
    }
    if (func_001E4160(s)) {
        func_00178640((char*)s + 0x120, 0xD);
        return 1;
    }
    return 0;
}
