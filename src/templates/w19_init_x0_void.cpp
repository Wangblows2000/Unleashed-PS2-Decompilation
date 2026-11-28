// Family template: self[1] = 0; self[0] = 0x01000001 (void). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self) {
    self[1] = 0;
    self[0] = 0x01000001;
}
