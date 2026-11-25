// Family template: tail call func_@A0@(D_@A1@, b[0]) with the small-data word D_@A1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* o, u32 a);
extern "C" void func_@SELF@(void* self, u32* b) {
    func_@A0@(D_@A1@, b[0]);
}
