// Family template: stores b at +0 and clears the word at +4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self, u32 b) {
    self[0] = b;
    self[1] = 0;
}
