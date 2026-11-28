// Family template (-O0): func_@A0@(self + 4, 1).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, int v);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + 4, 1);
}
