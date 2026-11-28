// Family template: *(s32*)self = 0; func_@A0@(self + 4); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" s32* func_@SELF@(s32* self) {
    *self = 0;
    func_@A0@(self + 1);
    return self;
}
