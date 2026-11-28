// Clears bit n in a bit array that starts at +0xC.
// Names unknown.
#include "common.h"
struct O { u8 p[0xC]; u32 bits[1]; };
extern "C" void func_00363520(O* o, int n) {
    u32 m = ~(1u << (n & 31));
    o->bits[n / 32] &= m;
}
