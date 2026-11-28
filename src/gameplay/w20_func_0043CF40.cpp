// -O0. Same shape as func_0043D4D0 with the state at +0 and the member at +4: returns 1 when the state is 0 or 2, else tries func_000FD610 and moves the state to 2.
// Names unknown.
#include "common.h"
extern "C" int func_000FD610(void* p);
struct O { int w0; u8 x4[4]; };
extern "C" int func_0043CF40(O* o) {
    if (o->w0 == 0) return 1;
    if (o->w0 == 2) return 1;
    if (!(u8)func_000FD610(o->x4)) return 0;
    o->w0 = 2;
    return 1;
}
