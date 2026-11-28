// Shifts a bit history word at +4 left by one and sets or clears bit 0 depending on whether a mask word overlaps the object's word at +0.
// Names unknown.
#include "common.h"
struct O { u32 w0; u32 w4; };
struct P { u32 p0; u32 p4; u32 w8; };
extern "C" void func_003ECE00(O* o, P* p) {
    o->w4 <<= 1;
    if (p->w8 & o->w0) o->w4 |= 1;
    else o->w4 &= ~1u;
}
