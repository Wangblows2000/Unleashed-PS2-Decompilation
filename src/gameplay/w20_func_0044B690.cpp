// Subtracts dt from the float at +0x174 and sets bit 0 of the halfword at +4 when the result is zero or less.
// Names unknown.
#include "common.h"
struct O { u8 p0[4]; u16 h4; u8 p1[0x16C]; f32 f174; };
extern "C" void func_0044B690(O* o, f32 dt) {
    o->f174 -= dt;
    if (o->f174 <= 0.0f) o->h4 |= 1;
}
