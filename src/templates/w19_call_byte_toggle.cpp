// Family template: if (*(u8*)self) func_@A0@(self, 0, 2); *(u8*)self = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* self, s32 a, s32 b);
extern "C" void func_@SELF@(u8* self) {
    if (*self) func_@A0@(self, 0, 2);
    *self = 0;
}
