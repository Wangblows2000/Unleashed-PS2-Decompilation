// If func_004EA370 returns a signed byte of at least 2, clears a halfword at +0x7B4, loads a pointer-to-member into +0x7B8 and calls it when set.
// Names unknown.
#include "common.h"
struct O;
typedef void (O::*PM)();
extern "C" PM D_00767EC0;
extern "C" int func_004EA370(void* o);
struct O { u8 pad[0x7B4]; s16 h; u8 p2[2]; PM pm; };
extern "C" void func_004ECF80(O* o) {
    if ((s8)func_004EA370(o) >= 2) {
        o->h = 0;
        o->pm = D_00767EC0;
        if (o->pm) (o->*(o->pm))();
    }
}
