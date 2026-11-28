// Family template: clears five words at the start of the object. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(s32* self) {
    self[0] = 0; self[1] = 0; self[2] = 0; self[3] = 0; self[4] = 0;
}
