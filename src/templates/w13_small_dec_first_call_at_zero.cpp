// Family template: decrements the first word and calls func_@A0@(this) when it reaches zero. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(s32* self) {
    if (--*self == 0) func_@A0@(self);
}
