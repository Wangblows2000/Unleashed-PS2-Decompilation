// Family template: func_@A0@(self); p = func_@A1@(self); func_@A2@(p + @N0@, @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" u8* func_@A1@(void* self);
extern "C" void func_@A2@(void* p, s32 v);
extern "C" void func_@SELF@(void* self) {
    func_@A0@(self);
    u8* p = func_@A1@(self);
    func_@A2@(p + @N0@, @N1@);
}
