// Family template: tail call func_@A0@(word at +@N0@, D_@A1@, D_@A2@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A1@[];
extern "C" char D_@A2@[];
extern "C" void func_@A0@(u32 a, const char* b, const char* c);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(*(u32*)(self + @N0@), D_@A1@, D_@A2@);
}
