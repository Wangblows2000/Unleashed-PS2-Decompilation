// Family template: stores the float argument at +@N0@, then tail call func_@A0@(this). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(f32*)(self + @N0@) = f;
    func_@A0@(self);
}
