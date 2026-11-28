// Family template: tail call func_@A0@(self + @N0@, b, self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* p, void* b, u8* self);
extern "C" void func_@SELF@(u8* self, void* b) {
    func_@A0@(self + @N0@, b, self);
}
