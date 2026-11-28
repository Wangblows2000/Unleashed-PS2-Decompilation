#include "common.h"
extern "C" void func_001F94C0(void*);
struct C_0086E170 { f32 x, y, z; C_0086E170() { func_001F94C0(this); } virtual ~C_0086E170() {} };
struct P { u8 p[0x18]; s32 w18; };
struct S { u8 p[0xE70]; P* pE70; };
extern "C" void func_0098B140(S*, C_0086E170*, C_0086E170*, C_0086E170*, C_0086E170*);
extern "C" void func_003F9040(P*, C_0086E170*, C_0086E170*, C_0086E170*, C_0086E170*);
extern "C" void func_003F8F20(P*, f32);
extern "C" void func_0098B060(S* s, f32 dt) {
    C_0086E170 a, b, c, d;
    if (s->pE70->w18 != 0) {
        func_0098B140(s, &a, &b, &c, &d);
        func_003F9040(s->pE70, &a, &b, &c, &d);
        func_003F8F20(s->pE70, dt);
    }
}
