// Updates the member at +0x1F0 with func_001F7E30; counts the float at +0x230 down by dt while positive, otherwise re-arms the state when func_001F8300 accepts the member at +0x220.
// Names unknown.
#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D80C0(void* p, f32 v);
extern "C" int func_001F8300(void* a, void* b);
extern "C" void GimSonicDashCircle_SendSpringImpulse(void* o);
extern "C" void func_003D63E0(void* o);
extern "C" void func_003D83D0(void* p, f32 v);
extern "C" void func_003D84C0(void* p, f32 v);
struct O { u8 p[0xC0]; u8 xC0[0x130]; u8 x1F0[0x30]; u8 x220[0x10]; f32 f230; };
extern "C" void func_003D5F30(O* o, f32 dt) {
    func_003D80C0(o->x1F0, func_001F7E30());
    if (o->f230 > 0.0f) {
        o->f230 = o->f230 - dt;
    } else if (func_001F8300(o->x220, o->xC0)) {
        o->f230 = 0.25f;
        GimSonicDashCircle_SendSpringImpulse(o);
        func_003D63E0(o);
        func_003D83D0(o->x1F0, 0.0f);
        func_003D84C0(o->x1F0, 1.0f);
    }
}
