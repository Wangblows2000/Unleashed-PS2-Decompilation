#include "common.h"
struct O { char pad[0x290]; f32 v; };
extern "C" void func_0025B4D0(O* o, f32 v) {
    if (!(0.0f <= v)) o->v = 0.0f;
    else if (!(v <= 8.0f)) o->v = 8.0f;
    else o->v = v;
}
