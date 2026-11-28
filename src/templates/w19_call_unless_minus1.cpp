// Family template: if (*self != -1) func_@A0@(self, *self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32* a, s32 b);
extern "C" void func_@SELF@(s32* self) {
    if (*self != -1) func_@A0@(self, *self);
}
