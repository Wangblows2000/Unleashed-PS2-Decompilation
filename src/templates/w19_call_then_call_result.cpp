// Family template: `func_@A1@(self, func_@A0@(self)); return 1;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* a);
extern "C" void func_@A1@(void* a, void* b);
extern "C" s32 func_@SELF@(void* self) {
    func_@A1@(self, func_@A0@(self));
    return 1;
}
