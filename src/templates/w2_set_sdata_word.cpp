// Family template: store the argument into a 32-bit small-data global (`jr $ra; sw $a0, D($gp)`), e.g. singleton
// instance setters. @A0@ the global.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A0@;
extern "C" void func_@SELF@(u32 v) {
    D_@A0@ = v;
}
