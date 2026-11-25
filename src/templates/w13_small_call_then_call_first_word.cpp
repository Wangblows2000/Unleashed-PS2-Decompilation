// Family template: calls func_@A0@(this), then func_@A1@(first word of this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(u32 a);
extern "C" void func_@SELF@(u32* self) {
    func_@A0@(self);
    func_@A1@(*self);
}
