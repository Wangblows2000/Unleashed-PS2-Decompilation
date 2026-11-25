// Family template: tail call func_@A0@(this + @N1@, float at +@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, f32 f);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N1@, *(f32*)(self + @N0@));
}
