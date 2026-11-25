// Family template: stores its argument into the word D_@A0@ (not small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@[];
extern "C" void func_@SELF@(u32 v) {
    D_@A0@[0] = v;
}
