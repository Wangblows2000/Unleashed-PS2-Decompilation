// Family template: ((s32*)self)[b] = func_@A0@(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* p);
extern "C" void func_@SELF@(s32* self, s32 b) {
    self[b] = func_@A0@(self);
}
