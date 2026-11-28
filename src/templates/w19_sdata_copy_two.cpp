// Family template: D_@A1@ = D_@A0@; D_@A2@ = D_@A0@ (three small-data words). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@;
extern s32 D_@A1@;
extern s32 D_@A2@;
extern "C" void func_@SELF@(void) {
    D_@A1@ = D_@A0@;
    D_@A2@ = D_@A0@;
}
