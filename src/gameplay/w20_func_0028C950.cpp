// Stores a pair of words at +0x18 and +0x1C and calls func_0028CBF0 when either differs.
// Names unknown.
#include "common.h"
extern "C" void func_0028CBF0(void* o);
struct O { u8 p[0x18]; int w18; int w1C; };
extern "C" void func_0028C950(O* o, int a, int b) {
    if (o->w18 != a || o->w1C != b) {
        o->w18 = a;
        o->w1C = b;
        func_0028CBF0(o);
    }
}
