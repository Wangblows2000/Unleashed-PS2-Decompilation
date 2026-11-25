// Family template: calls func_@A0@(this), then stores 1 in the u8 at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    *(self + @N0@) = 1;
}
