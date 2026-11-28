// Family template: if (func_@A0@(self, @N0@)) { func_@A1@(self, @N0@); func_@A2@(self); }. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* self, s32 k);
extern "C" void func_@A1@(u8* self, s32 k);
extern "C" void func_@A2@(u8* self);
extern "C" void func_@SELF@(u8* self) {
    if (func_@A0@(self, @N0@)) {
        func_@A1@(self, @N0@);
        func_@A2@(self);
    }
}
