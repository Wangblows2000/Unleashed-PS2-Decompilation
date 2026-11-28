// Family template: func_@A0@(self + @N0@, @N1@); func_@A1@(self, 1). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v);
extern "C" void func_@A1@(void* self, s32 v);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, @N1@);
    func_@A1@(self, 1);
}
