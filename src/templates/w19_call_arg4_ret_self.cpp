// Family template: func_@A0@(self, 4); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 b);
extern "C" void* func_@SELF@(void* self) {
    func_@A0@(self, 4);
    return self;
}
