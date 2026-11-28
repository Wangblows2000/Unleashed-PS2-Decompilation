// Subtracts func_001EC4E0 from the float at +0x20 and clamps the result at zero.
// Names unknown.
#include "common.h"
extern "C" f32 func_001EC4E0();
struct O { u8 p[0x20]; f32 f20; };
extern "C" void func_00401240(O* o) {
    f32 t = o->f20 - func_001EC4E0();
    o->f20 = t;
    if (t < 0.0f) o->f20 = 0.0f;
}
