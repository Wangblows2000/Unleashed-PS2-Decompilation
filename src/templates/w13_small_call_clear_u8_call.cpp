// Family template: calls func_@A0@(this), clears the u8 at +@N0@, then calls func_@A1@(this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    *(self + @N0@) = 0;
    func_@A1@(self);
}
