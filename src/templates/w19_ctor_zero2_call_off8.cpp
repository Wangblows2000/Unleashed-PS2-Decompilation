// Family template: self[0] = 0; self[1] = 0; func_@A0@(self + 8); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void* func_@SELF@(s32* self) {
    self[0] = 0;
    self[1] = 0;
    func_@A0@(self + 2);
    return self;
}
