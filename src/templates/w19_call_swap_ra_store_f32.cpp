// Family template: f32 member -= x; tail call func_@A0@(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* self);
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(f32*)(self + @N0@) = *(f32*)(self + @N0@) - x;
    func_@A0@(self);
}
