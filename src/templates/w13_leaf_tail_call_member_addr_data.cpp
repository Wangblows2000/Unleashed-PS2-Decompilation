// Family template: tail call func_@A0@(this + @N0@, D_@A1@) (D_@A1@ a string or table, TENTATIVE).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A1@[];
extern "C" void func_@A0@(void* p, const char* s);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, D_@A1@);
}
