// Family template: copies the u8 at +@N0@ to b[0], then tail call func_@A0@(this, b + 4) (serialisation step,
// TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, u8* b);
extern "C" void func_@SELF@(u8* self, u8* b) {
    *b = *(self + @N0@);
    func_@A0@(self, b + 4);
}
