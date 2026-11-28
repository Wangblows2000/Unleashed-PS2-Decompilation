// Family template: *(f32*)(self+@N0@) = func_@A0@(); keep self in saved register. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void);
extern "C" void func_@SELF@(u8* self) {
    *(f32*)(self + @N0@) = func_@A0@();
}
