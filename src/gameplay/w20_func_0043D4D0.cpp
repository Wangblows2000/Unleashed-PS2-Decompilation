// -O0. Returns 1 when the state at +0x30 is 0 or 2; otherwise returns 0 unless func_000FD610 on the member at +0x34 succeeds, in which case it sets the state to 2 and returns 1.
// Names unknown.
#include "common.h"
extern "C" int func_000FD610(void* p);
struct O { u8 p[0x30]; int w30; u8 x34[4]; };
extern "C" int func_0043D4D0(O* o) {
    if (o->w30 == 0) return 1;
    if (o->w30 == 2) return 1;
    if (!(u8)func_000FD610(o->x34)) return 0;
    o->w30 = 2;
    return 1;
}
