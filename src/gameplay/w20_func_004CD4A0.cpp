// loop set flag clear ptrs
// Names unknown.
#include "common.h"
struct P { u8 p0[4]; u16 fl; };
struct O { u8 p0[0x19C]; u32 n; u8 pad[0xC]; P* a[1]; };
extern "C" void func_004CD4A0(O* o) {
    for (u32 i = 0; i < o->n; i++) {
        if (o->a[i]) { o->a[i]->fl |= 1; o->a[i] = 0; }
    }
}
