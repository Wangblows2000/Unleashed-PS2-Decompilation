// Family template: returns the address of the small-data object D_@A0@ (addiu from $gp). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@;
extern "C" u32* func_@SELF@() {
    return &D_@A0@;
}
