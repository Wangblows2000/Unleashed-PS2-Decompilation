// Family template: for (i = 0; i < 2; i++) self[1 + i] = D_@A0@ (pointer-sized constant address); loop kept as is.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@SELF@(u8** self) {
    for (int i = 0; i < 2; i++) self[1 + i] = D_@A0@;
}
