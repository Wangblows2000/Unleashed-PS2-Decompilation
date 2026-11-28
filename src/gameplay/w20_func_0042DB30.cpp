// Clears 0x70 bytes starting at +0x40.
// Names unknown.
#include "common.h"
struct O { u8 p[0x40]; u8 b[0x70]; };
extern "C" void func_0042DB30(O* o) {
    for (u32 i = 0; i < 0x70; i++) o->b[i] = 0;
}
