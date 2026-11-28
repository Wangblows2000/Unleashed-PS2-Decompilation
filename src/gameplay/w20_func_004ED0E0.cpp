// Subtracts a rate from a countdown at +0x674; when it reaches zero or less, clears +0x678, loads a pointer-to-member into +0x7B8 and calls it.
// Names unknown.
#include "common.h"
struct O;
typedef void (O::*PM)();
extern "C" PM D_00767EE0;
struct O { u8 pad[0x674]; f32 a; u32 b; u8 p2[0x690 - 0x67C]; f32 d; u8 p3[0x7B8 - 0x694]; PM pm; };
extern "C" void func_004ED0E0(O* o) {
    o->a = o->a - o->d;
    if (o->a <= 0.0f) {
        o->b = 0;
        o->pm = D_00767EE0;
        if (o->pm) (o->*(o->pm))();
    }
}
