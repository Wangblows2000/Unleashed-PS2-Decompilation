#include "common.h"
struct OB { u8 u0[0x10]; };
struct O : OB {
    virtual void v0(); virtual void v1(); virtual s32 v2(); virtual s32 v3(); virtual void v4();
    virtual void v5(); virtual void v6(f32);
};
struct G { u8 p[8]; O* o; };
extern G* D_00872CE8;
extern "C" void func_00992720(void*, s32);
extern "C" u8 func_009923E0(void* self, s32 a1) {
    u8 r = 0;
    if (D_00872CE8 != 0) {
        O* o = D_00872CE8->o;
        if (a1 == 2) { r = o->v2(); o->v6(0.5f); }
        else if (a1 == 1) { r = o->v3(); o->v6(0.5f); func_00992720(self, 0); }
    }
    return r;
}
