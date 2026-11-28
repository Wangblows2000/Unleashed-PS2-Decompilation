// Clears a halfword at +0x7B2, calls func_00372800(func_00364F90(), 1, 0), then loads a pointer-to-member into +0x7B8 and calls it when set.
// Names unknown.
#include "common.h"
struct O;
typedef void (O::*PM)();
extern "C" PM D_00767E30;
extern "C" void* func_00364F90();
extern "C" void func_00372800(void* a, int b, int c);
struct O { u8 pad[0x7B2]; s16 h; u8 p2[4]; PM pm; };
extern "C" void func_004EB6F0(O* o) {
    o->h = 0;
    func_00372800(func_00364F90(), 1, 0);
    o->pm = D_00767E30;
    if (o->pm) (o->*(o->pm))();
}
