// Family template: if (**(u32**)(self+@N0@)) { func_@A0@(); func_@A1@(**(u32**)(self+@N0@)); func_@A2@(); }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@();
extern "C" void func_@A1@(u32 v);
extern "C" void func_@A2@();
extern "C" void func_@SELF@(u8* self) {
    if (**(u32**)(self + @N0@)) {
        func_@A0@();
        func_@A1@(**(u32**)(self + @N0@));
        func_@A2@();
    }
}
