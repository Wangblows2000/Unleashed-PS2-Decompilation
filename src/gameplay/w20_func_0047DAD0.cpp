// store byte, remap 2 to 1
// Names unknown.
#include "common.h"
extern "C" void func_0047DAD0(s8* o, int x) {
    *o = x;
    if ((s8)x == 2) *o = 1;
}
