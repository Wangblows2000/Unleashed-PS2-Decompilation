#include "common.h"
struct CVector_MORAY {
    f32 x; f32 y; f32 z;
    CVector_MORAY() {}
    virtual ~CVector_MORAY() {}
};
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual f32 v1();
    u8 pad[0x614 - 0x20]; f32 u614;
};
extern "C" CVector_MORAY func_001F7E60();
extern "C" void func_00994B50(O* s) {
    s->v1();
    f32 ty = func_001F7E60().y;
    s->u614 = s->u614 + ty * s->v1();
}
