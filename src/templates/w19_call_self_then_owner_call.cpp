// Family template: func_@A0@(self); func_@A1@(*(void**)(self+@N0@), @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* o, s32 v);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self);
    func_@A1@(*(void**)(self + @N0@), @N1@);
}
