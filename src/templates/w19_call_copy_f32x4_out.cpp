// Family template: f32 t[4]; func_@A0@(t); copy t to four members of self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(f32* out);
extern "C" void func_@SELF@(u8* self) {
    f32 t[4];
    func_@A0@(t);
    *(f32*)(self + @N0@) = t[0];
    *(f32*)(self + @N1@) = t[1];
    *(f32*)(self + @N2@) = t[2];
    *(f32*)(self + @N3@) = t[3];
}
