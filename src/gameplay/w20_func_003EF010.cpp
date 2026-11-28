// call, set flag on member, clear
// Names unknown.
#include "common.h"
struct P { u8 p0[4]; u16 fl; };
struct O { u8 p0[0x1E8]; P* p; u8 x[4]; };
extern "C" void func_002F39D0(void* p);
extern "C" void func_003EF010(O* o) {
    func_002F39D0(o->x);
    if (o->p) { o->p->fl |= 1; o->p = 0; }
}
