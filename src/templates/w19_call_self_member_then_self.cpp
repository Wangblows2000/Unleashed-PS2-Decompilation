// Family template: p = func_@A0@(self); func_@A1@(p + @N0@, @N1@); func_@A2@(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(void* self);
extern "C" void func_@A1@(void* p, s32 v);
extern "C" void func_@A2@(void* self);
extern "C" void func_@SELF@(void* self) {
    u8* p = func_@A0@(self);
    func_@A1@(p + @N0@, @N1@);
    func_@A2@(self);
}
