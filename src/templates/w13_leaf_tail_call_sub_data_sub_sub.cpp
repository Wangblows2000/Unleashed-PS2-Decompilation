// Family template: tail call func_@A0@(this + @N0@, D_@A1@, this + @N1@, this + @N2@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A1@[];
extern "C" void func_@A0@(void* a, const char* b, void* c, void* d);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, D_@A1@, self + @N1@, self + @N2@);
}
