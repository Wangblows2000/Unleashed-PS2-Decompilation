// accumulate float clamp 60, call
// Names unknown.
#include "common.h"
struct O { u8 p0[4]; u16 fl; u8 p1[0x23A]; f32 t; };
extern "C" f32 func_001F7E30(O* o);
extern "C" void func_003D8320(void* p, f32 f);
extern "C" void func_0042A660(O* o) {
    o->t += func_001F7E30(o);
    if (!(o->t < 60.0f)) { o->t = 60.0f; o->fl |= 1; }
    func_003D8320((u8*)o + 0x210, o->t);
}
