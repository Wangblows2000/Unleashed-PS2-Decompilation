// Family template: `func_@A1@(D_@A0@, 0)` tail call (D_@A0@ small-data pointer). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A0@;
extern "C" void func_@A1@(void* a, s32 b);
extern "C" void func_@SELF@(void) {
    func_@A1@(D_@A0@, 0);
}
