// Family template: for (i = 0; i < 4; i++) func_@A0@(self, i). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, s32 i);
extern "C" void func_@SELF@(void* self) {
    s32 i;
    for (i = 0; i < 4; i++) func_@A0@(self, i);
}
