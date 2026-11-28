// Copies a three-float vector to +0x20 and sets bit 9 of the halfword at +8.
// Names unknown.
#include "common.h"
struct V { f32 x, y, z; };
struct O { u8 p[8]; u16 h8; u8 q[0x20 - 0xA]; V v; };
extern "C" void func_002C56D0(O* o, V* v) {
    o->v = *v;
    o->h8 |= 0x200;
}
