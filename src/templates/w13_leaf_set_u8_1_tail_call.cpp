// Family template: stores 1 into the u8 at +@N0@, then tail call func_@A0@(this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    *(self + @N0@) = 1;
    func_@A0@(self);
}
