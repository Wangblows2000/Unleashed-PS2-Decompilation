#include "common.h"
struct C_0086CAC8 {
    f32 x; f32 y; f32 z;
    C_0086CAC8() {}
    virtual ~C_0086CAC8() {}
};
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual f32 v1();
    u8 pad[0x614 - 0x20]; f32 u614;
};
extern "C" C_0086CAC8 func_001F7E60();
extern "C" void func_00994B50(O* s) {
    s->v1();
    f32 ty = func_001F7E60().y;
    s->u614 = s->u614 + ty * s->v1();
}
