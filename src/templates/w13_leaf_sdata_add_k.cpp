// Family template: adds @N0@ to the small-data word D_@A0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@;
extern "C" void func_@SELF@() {
    D_@A0@ += @N0@;
}
