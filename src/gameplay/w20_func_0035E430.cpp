// fill 8 words zero
// Names unknown.
#include "common.h"
struct O { u8 p[0x40]; u32 a[8]; };
extern "C" void func_0035E430(O* o) {
    for (int i = 0; i < 8; i++) o->a[i] = 0;
}
