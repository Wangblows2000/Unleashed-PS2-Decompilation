// Family template: tail call func_@A0@((word at +@N0@) + @N1@, D_@A1@, D_@A2@, a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" char D_@A1@[];
extern "C" char D_@A2@[];
extern "C" void func_@A0@(void* p, const char* b, const char* c, void* d);
extern "C" void func_@SELF@(u8* self, void* a) {
    func_@A0@(*(u8**)(self + @N0@) + @N1@, D_@A1@, D_@A2@, a);
}
