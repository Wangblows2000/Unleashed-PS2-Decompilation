// Family template: tail call func_@A0@(b, *a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* b, u32 a);
extern "C" void func_@SELF@(u32* a, void* b) {
    func_@A0@(b, *a);
}
