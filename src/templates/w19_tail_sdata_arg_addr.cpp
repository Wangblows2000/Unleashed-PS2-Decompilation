// Family template: `func_@A1@(D_@A0@, &D_@A2@)` tail call (D_@A0@ small-data pointer, D_@A2@ global). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A0@;
extern "C" u8 D_@A2@[];
extern "C" void func_@A1@(void* a, void* b);
extern "C" void func_@SELF@(void) {
    func_@A1@(D_@A0@, D_@A2@);
}
