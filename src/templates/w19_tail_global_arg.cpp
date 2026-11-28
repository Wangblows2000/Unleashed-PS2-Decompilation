// Family template: tail call func_@A0@(self, D_@A1@) with a global address argument. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@SELF@(void* self) {
    func_@A0@(self, D_@A1@);
}
