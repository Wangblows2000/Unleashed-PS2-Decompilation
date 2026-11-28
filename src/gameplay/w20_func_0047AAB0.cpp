// Clears three bytes starting at +0x440.
// Names unknown.
#include "common.h"
struct O { u8 p[0x440]; u8 b[3]; };
extern "C" void func_0047AAB0(O* o) {
    for (int i = 0; i < 3; i++) o->b[i] = 0;
}
