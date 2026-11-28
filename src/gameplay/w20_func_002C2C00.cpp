// call on member if set
// Names unknown.
#include "common.h"
struct E { void* w; u8 p[0x10]; };
struct O { u8 pad[0x18]; E e[8]; };
extern "C" void func_006AB278(void* p);
extern "C" void func_002C2C00(O* o, int i) {
    if (o->e[i].w) func_006AB278(o->e[i].w);
}
