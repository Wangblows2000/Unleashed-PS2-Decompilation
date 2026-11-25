// Family template: calls func_@A1@(this + @N0@, func_@A0@(this)). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* p);
extern "C" void func_@A1@(void* p, void* v);
extern "C" void func_@SELF@(u8* self) {
    func_@A1@(self + @N0@, func_@A0@(self));
}
