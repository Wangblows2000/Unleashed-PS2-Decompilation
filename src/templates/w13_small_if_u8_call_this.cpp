// Family template: if the u8 at +@N0@ is set, calls func_@A0@(this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    if (*(self + @N0@)) func_@A0@(self);
}
