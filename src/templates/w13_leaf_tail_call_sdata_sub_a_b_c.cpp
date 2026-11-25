// Family template: tail call func_@A0@((small-data pointer D_@A1@) + @N0@, a, b, c). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A1@;
extern "C" void func_@A0@(void* p, void* a, void* b, void* c);
extern "C" void func_@SELF@(void* a, void* b, void* c) {
    func_@A0@(D_@A1@ + @N0@, a, b, c);
}
