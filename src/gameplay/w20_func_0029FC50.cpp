// Calls func_001EF3E0 on the first word of the sub-object at +0x110 when func_0029EB60 returns a signed byte of at least 2.
// Names unknown.
#include "common.h"
extern "C" int func_0029EB60(void* p);
extern "C" void func_001EF3E0(void* p);
struct Q { void* a0; };
struct O { u8 p0[0x110]; Q* p110; };
extern "C" void func_0029FC50(O* o) {
    Q* q = o->p110;
    if ((s8)func_0029EB60(q) >= 2) func_001EF3E0(q->a0);
}
